# Arduino - proiect sincretic si teme de laborator

Cod, scheme si verificari pentru Arduino UNO R3, organizate in doua parti separate.

| Folder | Continut |
|---|---|
| [proiect](proiect/README.md) | Proiectul de reglare PID a temperaturii: prototip Tinkered, scheme, firmware si jurnalul prezentat pe Campus. |
| [teme](teme/README.md) | Temele de laborator, cu programe, cerinte si rezultate de simulare. |

## Tema 2 - LCD si temperatura

- [Cerinta si variantele de cod](teme/tema-02/README.md).
- [Cod LM35 in format TXT](teme/tema-02/Tema2_LM35_Timer1.txt), identic cu programul INO pentru senzorul cerut.
- [Cod TMP36 in format TXT](teme/tema-02/Tema2_TMP36_Timer1.txt), pentru simularea Tinkercad.
- [Verificari executate](teme/tema-02/verificare.md).

ADC0 este configurat prin registre, iar Timer1 genereaza actualizarea la fiecare secunda. Compilarea, citirile simulate si trecerea ceasului peste miezul noptii au fost verificate.

## Proiectul de reglare a temperaturii

- [Stadiul din 16.11.2026](proiect/progres/2026-11-16.md): schema revizuita, analiza in simulare si primele componente cumparate.
- [Exportul Tinkered din octombrie](proiect/tinkered/README.md): surse, schema, cablare 3D si documentatie pentru prototipul initial.
- [Jurnalul din 17.10.2026](proiect/progres/2026-10-17.md), cu imaginile originale.
- [Rezumatul actual in HTML](proiect/progres/2026-11-16.html), folosit si pentru actualizarea de pe Campus.

Au fost cumparate LCD-ul 16x2, adaptorul I2C, o bareta de pini, un breadboard si doua seturi de fire pentru semnale. Completarea achizitiilor, montajul si probele termice urmeaza.

Tema 2 este independenta de proiectul PID. Pentru proiectul PID, functionarea termica si protectiile montajului complet nu au fost validate fizic. Rezultatele software, verificarile structurale si simularile sunt marcate distinct in documentatie.
