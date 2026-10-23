# Verificarea Temei 2 - 23.10.2026

| Verificare | Rezultat |
|---|---|
| Compilare AVR independenta - LM35 | PASS: 5954 octeti Flash, 294 octeti RAM statica |
| Compilare AVR independenta - TMP36 | PASS: 5958 octeti Flash, 294 octeti RAM statica |
| Compilare si rulare in Tinkercad | PASS pentru ambele variante |
| LCD: temperatura si ceas | PASS, caracterele afisate au fost citite din modelul LCD |
| Ceas bazat pe Timer1 | PASS: incrementari consecutive; observat inclusiv dupa peste 3 minute simulate |
| Revenire la miezul noptii | PASS: 23:59:58 → 23:59:59 → 00:00:00 → 00:00:01 |
| Conexiunile circuitului final | 18/18 conexiuni directe verificate |
| Codul Tinkercad fata de fisierul din repository | Identic, verificat prin SHA-256 |
| Salvare si reincarcare circuit | PASS: 5 componente, 18 fire, acelasi cod si setari initiale |
| Avarii raportate de modelele de componente in circuitul final | Niciuna observata |
| Masuratori pe montaj fizic | NEEFECTUATE |

Compilarea independenta a folosit AVR-GCC 16.1.0 si nucleul Arduino AVR, cu tinta ATmega328P la 16 MHz. Cele patru avertismente `unused parameter` provin din `new.cpp` al nucleului Arduino. Nu au fost avertismente pentru codul temei.

## Senzor TMP36 in Tinkercad

| Temperatura impusa | Temperatura afisata | Abatere |
|---|---|---|
| -10°C | -10.0 C | +0.0°C |
| 0°C | -0.2 C | -0.2°C |
| 50°C | 50.1 C | +0.1°C |
| 100°C | 99.9 C | -0.1°C |
| 25°C | 24.7 C | -0.3°C |

## Varianta LM35, cu tensiuni echivalente

In timpul acestui test, senzorul virtual a fost deconectat de la A0 si a fost folosit temporar un potentiometru drept sursa de tensiune. A rulat codul LM35, cu offset zero. Acesta este un test al conversiei ADC si al programului, fara un senzor LM35 fizic.

| Tensiune configurata | Echivalent LM35 | Temperatura afisata |
|---|---|---|
| 250 mV | 25°C | 24.9 C |
| 500 mV | 50°C | 49.8 C |
| 1000 mV | 100°C | 100.1 C |

Circuitul final a fost readus la senzorul TMP36, 25°C si ora initiala 12:00:00. Sursa temporara de test a fost eliminata. Rezultatele detaliate sunt in [verificare.json](verificare.json), iar legaturile in [conexiuni.csv](conexiuni.csv).

Aceste verificari nu masoara precizia fizica a senzorului, a referintei AVCC sau deriva oscilatorului. Prototipul acestei teme nu contine bec si nu verifica transferul termic al proiectului PID.

![Simularea Tinkercad cu temperatura si ceas pe LCD](simulare_tinkercad.png)
