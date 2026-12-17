// Regulator de temperatură 1.6 • Arduino UNO R3 / ATmega328P, 16 MHz.
// În IDE selectează Arduino Uno. Verifică montajul cu alimentarea de 12 V scoasă.
// setup() și loop() se găsesc în adapter.cpp. Algoritmul este în core.cpp.
// Pentru calibrare citește config.h. Setările din EEPROM au prioritate față de
// valorile inițiale din core.h. Verifică toți cei șapte parametri din meniu.
#include <Wire.h>
#include <EEPROM.h>
#include <hd44780.h>
