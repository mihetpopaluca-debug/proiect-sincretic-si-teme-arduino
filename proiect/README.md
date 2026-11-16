# Proiect sincretic - reglarea temperaturii cu Arduino si PID

Proiect de reglare a temperaturii cu Arduino UNO R3, senzor LM35, bec incandescent de c.c. de minimum 5 W, afisaj LCD 16x2, patru butoane si parametri salvati in EEPROM.

## Stadiu la 16.11.2026

Am revizuit schema si alegerea pieselor si am analizat modelul termic si reglajele PID in simulare. Am cumparat afisajul, adaptorul I2C, materialele pentru probele de semnal, tuburile izolatoare si cinci sigurante termice. Mai raman de achizitionat celelalte piese si ansamblul bec-soclu. Montajul complet si verificarile termice urmeaza.

- [Progresul actual si componentele cumparate](progres/2026-11-16.md).
- [Rezumatul actual in HTML](progres/2026-11-16.html).

## Documentatie si istoric

- [Cerinta profesorului](cerinte_proiect.txt).
- [Prototipul Tinkered din octombrie](tinkered/README.md).
- [Jurnalul prezentat pe Campus la 17.10.2026](progres/2026-10-17.md).
- [Acelasi jurnal in HTML](progres/2026-10-17.html), cu imaginile din folderul `progres/images`.
- [Actualizarea din 23.10.2026](progres/2026-10-23.md).

Exportul Tinkered pastreaza prototipul din octombrie, cu potentiometru in locul LM35 si rezistente in locul becului. Nu a fost reexportat pentru selectia actuala de piese si nu include o bucla termica reala intre bec si senzor. Configuratia de lucru actuala este descrisa in jurnalul din 16.11.2026; functionarea montajului complet ramane de verificat fizic.

Schema, cablarea si sursele sunt incluse. Modelele 3D proprietare ale platformei nu au fost exportate si nu sunt pretinse ca fiind incluse.

Jurnalul include textul prezentat pe Campus si imaginile prototipurilor.
