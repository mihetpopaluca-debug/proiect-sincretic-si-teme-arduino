// Simulare pe calculator. Nu încarcă nimic pe placă.
// Se leagă la core.cpp din proiectul curent. Rezultatele sunt ipotetice.
#include "core.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

using namespace pidproj;

struct Scenariu {
    std::string nume;
    double eta, G, C, tauS, referinta, eroareSenzor;
    int timpRacire;
    bool perturbatie, ventilatie, senzorDesprins;
};

float citire(double temperatura, double referinta) {
    // O intrare stabilă dă același cod de 16 ori. Pragul ideal este la jumătate de pas.
    const int cod = std::lround(temperatura * 10 * 1024 / referinta);
    return adcTemperature(16 * std::max(0, std::min(1023, cod)));
}

void simuleaza(const Scenariu& caz) {
    const double Ta = 25.0;
    const double h = cfg::SAMPLE_MS / 1000.0;
    const int pornire = 1000;
    double corp = Ta, senzor = Ta;
    Controller c;
    c.settings.cool = caz.timpRacire;
    c.lcdReady = true;
    const float initial = citire(Ta + caz.eroareSenzor, caz.referinta);
    for (int i = 3; i >= 1; --i) {
        c.sample(initial, initial, true, pornire - i * cfg::SAMPLE_MS);
    }
    if (!c.start(pornire)) {
        std::cerr << "Pornire respinsă în scenariul " << caz.nume << '\n';
        std::exit(2);
    }
    const int durata = c.settings.heat + c.settings.hold + c.settings.cool;
    for (int ms = 0; ms <= durata * 1000; ms += cfg::SAMPLE_MS) {
        const double t = ms / 1000.0;
        const int acum = pornire + ms;
        if (ms > 0) {
            // Comanda din intervalul anterior este constantă. Soluția exactă a celor
            // două ecuații cuplate evită aproximația S(k+1) calculată doar din T(k+1).
            const bool curentAer = caz.ventilatie && ms > 270000 && ms <= 320000;
            const double G = caz.G * (curentAer ? 1.2 : 1.0);
            const double tau = caz.C / G;
            const double echilibru = Ta + caz.eta * 5 * c.pwm / (255.0 * G);
            const double a = std::exp(-h / tau), b = std::exp(-h / caz.tauS);
            const double transfer = std::abs(tau - caz.tauS) < 1e-8
                ? (h / tau) * a : tau * (a - b) / (tau - caz.tauS);
            senzor = echilibru + (senzor - echilibru) * b + (corp - echilibru) * transfer;
            corp = echilibru + (corp - echilibru) * a;
            if (caz.senzorDesprins) senzor = Ta;
        }
        const unsigned mascaCitita = c.sink;
        const double echivalent = senzor + caz.eroareSenzor;
        const float a0 = citire(echivalent * cfg::disturbanceGain(mascaCitita), caz.referinta);
        const float a1 = citire(echivalent, caz.referinta);
        c.sample(a0, a1, true, acum);
        if (caz.perturbatie && (ms == 260000 || ms == 330000)) c.toggle(acum);
        c.tick(acum);
        std::cout << caz.nume << ',' << t << ',' << corp << ',' << senzor << ','
                  << c.measured << ',' << c.safety << ',' << c.setpoint << ','
                  << int(c.pwm) << ',' << phaseName(c.phase) << ',' << faultName(c.fault)
                  << ',' << mascaCitita << ',' << int(c.sink) << '\n';
        if (!c.running()) break;
    }
}

int main() {
    // Parametrii sunt scenarii de sensibilitate. Nu reprezintă măsurători.
    const Scenariu cazuri[] = {
        {"nominal",      .8, .10,  8,  2, 5000, 0, 420, false, false, false},
        {"perturbatie",  .8, .10,  8,  2, 5000, 0, 420, true,  false, false},
        {"aer",          .8, .10,  8,  2, 5000, 0, 420, false, true,  false},
        {"pierderi",     .8, .20,  8,  2, 5000, 0, 420, false, false, false},
        {"masa",         .8, .10, 30,  2, 5000, 0, 420, false, false, false},
        {"intarziere",   .8, .10,  8, 20, 5000, 0, 420, false, false, false},
        {"referinta",    .8, .10,  8,  2, 4750, 0, 420, false, false, false},
        {"abatere",      .8, .10,  8,  2, 5000, 2, 420, false, false, false},
        {"racire",       .8, .10,  8,  2, 5000, 0,  60, false, false, false},
        {"desprins",     .8, .10,  8,  2, 5000, 0, 420, false, false, true},
        {"transfer",    .35, .12,  8,  2, 5000, 0, 420, false, false, false},
        {"aer_lent",     .8, .10,  8, 60, 5000, 0, 420, false, false, false}
    };
    std::cout << "caz,t_s,corp_C,senzor_C,A0_filtrat_C,A1_C,tinta_C,pwm,faza,eroare,masca_citita,masca_noua\n";
    std::cout << std::fixed << std::setprecision(6);
    for (const Scenariu& caz : cazuri) simuleaza(caz);
}
