"""Teste pe PC si model termic pentru PID 1.6. Nu comunica cu placa."""
import csv
import itertools
import math
from pathlib import Path
import shutil
import statistics
import subprocess
import tempfile

folder = Path(__file__).resolve().parent
firmware = folder.parent / 'firmware' / 'PID_Controller'
teste = folder / 'teste'


def executa(source, tmp):
    exe = Path(tmp) / (source.stem + '.exe')
    include = ['-I', str(firmware)]
    if source.parent == teste:
        include.extend(['-I', str(teste / 'stubs')])
    subprocess.run(['g++', '-std=c++11', '-O2', *include, str(source),
                    str(firmware / 'core.cpp'), '-o', str(exe)], check=True)
    return subprocess.run([str(exe)], cwd=tmp, check=True, text=True,
                          stdout=subprocess.PIPE).stdout


def verifica_electric():
    # Iesirea ideala a LM35 la 50 °C este 0,5 V. Rezistentele sunt in ohmi.
    for mask in range(4):
        def divizor(r1, r3, r4, r5):
            g = (1 / r3 if mask & 1 else 0) + (1 / (r4 + r5) if mask & 2 else 0)
            a0 = .5 / (1 + r1 * g)
            assert abs((.5 - a0) / r1 - g * a0) < 1e-14
            return a0

        values = [2200, 100000, 100000, 100000]
        corners = [divizor(*(v * f for v, f in zip(values, factors)))
                   for factors in itertools.product([.99, 1.01], repeat=4)]
        print(f'Masca {mask}, A0 = {1000 * divizor(*values):.2f} mV '
              f'({1000 * min(corners):.2f} ... {1000 * max(corners):.2f} mV la ±1%)')

    # Bec la regim nominal, apoi incalzire continua in modelul de referinta.
    P, V, G, C, eta = 5, 12, .10, 8, .8
    I = P / V
    R = V ** 2 / P
    assert math.isclose(I * R, V) and math.isclose(I ** 2 * R, P)
    t = -C / G * math.log(1 - 25 * G / (eta * P))
    assert math.isclose(eta * P / G * (1 - math.exp(-t * G / C)), 25)
    print(f'I={I:.5f} A, R={R:.4f} ohm, t50 la PWM 255 constant={t:.4f} s')


def verifica_model(output):
    cases = {}
    for raw in csv.DictReader(output.splitlines()):
        row = {k: v if k in ('caz', 'faza', 'eroare') else float(v)
               for k, v in raw.items()}
        cases.setdefault(row['caz'], []).append(row)
    heat = {'pierderi', 'masa', 'desprins', 'transfer'}
    done = {'nominal', 'perturbatie', 'aer', 'intarziere', 'referinta', 'abatere', 'aer_lent'}
    assert set(cases) == heat | done | {'racire'}
    print('caz,stare,eroare,t_final_s,T_max_corp_C,T_final_corp_C,t_50_corp_s,MAE_HOLD_K')
    for name, rows in cases.items():
        end = rows[-1]
        fault = 'HEAT TIME' if name in heat else 'COOL TIME' if name == 'racire' else 'NONE'
        assert end['faza'] == ('DONE' if name in done else 'ERROR'), name
        assert end['eroare'] == fault and end['pwm'] == 0, name
        assert all(0 <= r['pwm'] <= (128 if r['faza'] == 'COOL' else 255) for r in rows), name
        hold = [abs(r['corp_C'] - 50) for r in rows if r['faza'] == 'HOLD']
        mae = f'{statistics.mean(hold):.3f}' if hold else '-'
        crossing = next((r['t_s'] for r in rows if r['corp_C'] >= 50), '-')
        peak = max(r['corp_C'] for r in rows)
        print(f"{name},{end['faza']},{fault},{end['t_s']},{peak:.3f},"
              f"{end['corp_C']:.3f},{crossing},{mae}")
        if name == 'nominal':
            assert end['t_s'] == 780 and 49 <= peak <= 51 and crossing != '-'
            assert {r['faza'] for r in rows} == {'HEAT', 'HOLD', 'COOL', 'DONE'}
        if name in ('referinta', 'abatere'):
            assert peak < 50  # DONE poate aparea si sub temperatura ceruta.


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Rulati fara optiunea -O pentru a pastra verificarile.')
    if not shutil.which('g++'):
        raise SystemExit('Este necesar g++ in PATH.')
    with tempfile.TemporaryDirectory() as tmp:
        for name in ('core', 'adapter', 'commissioning', 'limite'):
            print(executa(teste / f'tests_{name}.cpp', tmp), end='')
        verifica_electric()
        verifica_model(executa(folder / 'model.cpp', tmp))
