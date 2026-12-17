# Arduino - proiect sincretic si teme de laborator

Cod, scheme si verificari pentru Arduino UNO R3, organizate in doua parti separate.

| Folder | Continut |
|---|---|
| [proiect](proiect/README.md) | Proiectul de reglare PID a temperaturii: firmware, simulari, scheme si jurnalul de progres. |
| [teme](teme/README.md) | Temele de laborator, cu programe, cerinte si rezultate de simulare. |

## Tema 2 - LCD si temperatura

- [Cerinta si variantele de cod](teme/tema-02/README.md).
- [Cod LM35 in format TXT](teme/tema-02/Tema2_LM35_Timer1.txt), identic cu programul INO pentru senzorul cerut.
- [Cod TMP36 in format TXT](teme/tema-02/Tema2_TMP36_Timer1.txt), pentru simularea Tinkercad.
- [Verificari executate](teme/tema-02/verificare.md).

ADC0 este configurat prin registre, iar Timer1 genereaza actualizarea la fiecare secunda. Compilarea, citirile simulate si trecerea ceasului peste miezul noptii au fost verificate.

## Proiectul de reglare a temperaturii

- [Stadiul din 17.12.2026](proiect/progres/2026-12-17.md) si [etapa din noiembrie](proiect/progres/2026-11-16.md).
- [Programele pentru Arduino UNO](proiect/firmware/README.md) si [rezultatele simularii termice](proiect/simulare/README.md).
- [Prototipul Tinkered](proiect/tinkered/README.md) si [jurnalul din octombrie](proiect/progres/2026-10-17.md).

Am incheiat achizitiile pentru proiect si am compilat programul de reglare. Urmeaza verificarea ultimelor piese, montajul si probele termice. Rezultatele simularii descriu comportarea modelului. Functionarea circuitului si a protectiilor ramane de verificat experimental.
