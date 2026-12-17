# Firmware pentru Arduino UNO R3

- [PID_Controller.ino](PID_Controller/PID_Controller.ino) este programul de lucru, versiunea 1.6. `adapter.cpp` contine `setup()` si `loop()`, iar `core.cpp` implementeaza regulatorul, meniul si salvarea celor sapte parametri in EEPROM.
- [Test1_rulare_program.ino](Test1_rulare_program/Test1_rulare_program.ino) verifica doar LED-ul integrat al placii.

## Compilare

In Arduino IDE se selecteaza **Arduino Uno** (ATmega328P, 16 MHz). Pentru regulator se instaleaza **hd44780** 1.3.2 de Bill Perry din Library Manager. Wire si EEPROM sunt incluse in Arduino AVR Boards 1.8.8. Fisierele din directorul sketch-ului raman impreuna. Sursa de 12 V ramane deconectata la programare.

Cu Arduino CLI, din radacina repository-ului, se pot verifica ambele programe dupa instalarea pachetelor.

```sh
arduino-cli compile --fqbn arduino:avr:uno proiect/firmware/PID_Controller
arduino-cli compile --fqbn arduino:avr:uno proiect/firmware/Test1_rulare_program
```

Am compilat ambele programe pentru UNO cu Arduino CLI 1.5.1 si AVR-GCC 16.2.0 din MSYS2 in locul compilatorului inclus in pachetul placii. Regulatorul ocupa 23 586 octeti in flash si 1 005 octeti de RAM statica. La verificare am indicat compilatorul prin `--build-property "runtime.tools.avr-gcc.path=<director AVR-GCC>"` si copia locala a bibliotecii prin `--library <director hd44780>`. Dimensiunile pot varia cu versiunea compilatorului.

## Configuratia pentru montaj

| Pini UNO | Functie |
|---|---|
| A0, A1 | Acelasi LM35DZ. A0 este intrarea regulatorului. A1 urmareste temperatura fara perturbatia aplicata pe A0. |
| D10, D11 | Perturbatii pe A0 prin 100 kΩ, respectiv 200 kΩ. Pinii comuta intre iesire LOW si intrare fara pull-up. |
| D9 | Comanda PWM a tranzistorului IRL540NPBF prin 330 Ω, cu 10 kΩ intre poarta si sursa. |
| D2, D3, D4, D5 | OK, Cancel, +, −. Butoane active la nivel LOW. |
| A4, A5 | SDA si SCL pentru LCD 16x2 cu adaptor I2C. |

Valorile din [config.h](PID_Controller/config.h) pentru referinta ADC (5 000 mV) si corectia senzorului (0 °C) sunt provizorii. Dupa calibrare se recompileaza programul. Inaintea probei se verifica parametrii din meniu, deoarece valorile valide din EEPROM au prioritate. Dupa o eroare de salvare, valorile din RAM pot diferi de cele pastrate in EEPROM. Reglajele initiale pot comanda puterea maxima.

A1 depinde de acelasi senzor ca A0. Protectia termica independenta si fixarea senzorului trebuie verificate inainte de alimentarea becului.
