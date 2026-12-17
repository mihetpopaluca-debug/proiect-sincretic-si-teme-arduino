#include "core.h"
#include <Arduino.h>
#include <EEPROM.h>
#include <Wire.h>
#include <avr/wdt.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

using namespace pidproj;
#ifdef ARDUINO_ARCH_AVR
uint8_t resetCause __attribute__((section(".noinit")));
void captureReset() __attribute__((naked, section(".init3")));
void captureReset() {
  resetCause = MCUSR;
  MCUSR = 0;
  wdt_disable();
}
#else
uint8_t resetCause = 0; // Numai pentru testele pe PC.
#endif
hd44780_I2Cexp lcd; // Caută adresa și conexiunile unui adaptor I²C compatibil.
Controller controller;
UI ui;
Button buttons[4];
uint8_t readEEPROM(uint16_t a) {
  return EEPROM.read(a);
}
void writeEEPROM(uint16_t a, uint8_t b) {
  EEPROM.update(a, b);
}
Store storage(readEEPROM, writeEEPROM);
uint32_t lastSample = 0, lastDisplay = 0, lastLog = 0, sinkChanged = 0;
uint8_t appliedSink = 0;
uint16_t lastA0 = 0, lastA1 = 0;

// D10/D11 rămân intrări fără pull-up sau ieșiri LOW. HIGH ar injecta curent spre senzor.
void applyOutputs(uint32_t now) {
  analogWrite(cfg::HEATER, controller.running() ? controller.pwm : 0);
  uint8_t sink = controller.running() && controller.disturbance ? controller.sink : 0;
  if (sink != appliedSink) {
    appliedSink = sink;
    sinkChanged = now;
  }
  const uint8_t pins[] = {cfg::DIST, cfg::DIST2};
  for (uint8_t i = 0; i < 2; ++i) {
    digitalWrite(pins[i], LOW); // Eliminăm pull-up înainte de schimbarea direcției.
    pinMode(pins[i], sink & (1 << i) ? OUTPUT : INPUT);
  }
}
void acquire(uint32_t now) {
  if (uint32_t(now - lastSample) < cfg::SAMPLE_MS || uint32_t(now - sinkChanged) < 2)
    return;
  lastSample = now;
  uint16_t a = 0, b = 0;
  bool ok = true;
  analogRead(A0); // Ignorăm prima conversie după fiecare schimbare de canal.
  for (uint8_t i = 0; i < 16; ++i) {
    uint16_t x = analogRead(A0);
    a += x;
    if (x < 1 || x > 1022)
      ok = false;
  }
  analogRead(A1);
  for (uint8_t i = 0; i < 16; ++i) {
    uint16_t x = analogRead(A1);
    b += x;
    if (x < 1 || x > 1022)
      ok = false;
  }
  lastA0 = a;
  lastA1 = b;
  controller.sample(adcTemperature(a), adcTemperature(b), ok, now);
}
bool writeDisplayRow(uint8_t row, const char *text) {
  if (lcd.setCursor(0, row) != 0)
    return false;
  const size_t length = strlen(text);
  if (lcd.print(text) != length)
    return false;
  for (size_t i = length; i < 16; ++i)
    if (lcd.write(' ') != 1)
      return false;
  return true;
}
void display(uint32_t now) {
  if (!controller.lcdReady || uint32_t(now - lastDisplay) < cfg::DISPLAY_MS)
    return;
  lastDisplay = now;
  char l1[17], l2[17];
  ui.lines(controller, now, l1, l2);
  // Lipsa confirmării la scriere poate apărea și fără depășirea timpului I²C.
  const bool written = writeDisplayRow(0, l1) && writeDisplayRow(1, l2);
  const bool timedOut = Wire.getWireTimeoutFlag();
  if (!written || timedOut) {
    if (timedOut)
      Wire.clearWireTimeoutFlag();
    controller.lcdReady = false;
    controller.fail(Fault::LCD);
  }
}

void log(uint32_t now) {
  if (uint32_t(now - lastLog) < cfg::LOG_MS)
    return;
  lastLog = now;
  // Jurnal CSV la 115200 baud. Coloana target_C urmează referința variabilă în COOL.
  Serial.print(now);
  Serial.print(',');
  Serial.print(controller.measured, 2);
  Serial.print(',');
  Serial.print(controller.safety, 2);
  Serial.print(',');
  Serial.print(controller.setpoint, 2);
  Serial.print(',');
  Serial.print(controller.pwm);
  Serial.print(',');
  Serial.print(phaseName(controller.phase));
  Serial.print(',');
  Serial.print(controller.remaining(now));
  Serial.print(',');
  Serial.print(controller.disturbance);
  Serial.print(',');
  Serial.print(controller.sink);
  Serial.print(',');
  Serial.print(lastA0 / 16.0f, 2);
  Serial.print(',');
  Serial.print(lastA1 / 16.0f, 2);
  Serial.print(',');
  Serial.println(faultName(controller.fault));
}
void setup() {
  digitalWrite(cfg::HEATER, LOW);
  pinMode(cfg::HEATER, OUTPUT);
  digitalWrite(cfg::DIST, LOW);
  pinMode(cfg::DIST, INPUT);
  digitalWrite(cfg::DIST2, LOW);
  pinMode(cfg::DIST2, INPUT);
  const uint8_t pins[] = {cfg::OK, cfg::CANCEL, cfg::PLUS, cfg::MINUS};
  for (uint8_t i = 0; i < 4; ++i)
    pinMode(pins[i], INPUT_PULLUP);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
  analogReference(DEFAULT);
  Serial.begin(115200);
  Serial.println(F("BOOT PID 1.6 | D9 OFF | D10/D11 Hi-Z"));
  Wire.begin();
  Wire.setWireTimeout(25000, true);
  int status = lcd.begin(16, 2);
  controller.lcdReady = (status == 0);
  if (!controller.lcdReady)
    controller.fail(Fault::LCD);
  else
    lcd.backlight();
  if (!storage.load(controller.settings)) {
    // Păstrăm datele valide în formatul 2. Calibrarea este în config.h.
    controller.settings = Settings();
    if (!storage.save(controller.settings))
      controller.fail(Fault::EEPROM);
  }
  if (resetCause & _BV(WDRF))
    controller.fail(Fault::WATCHDOG);
  Serial.println(F("time_ms,temp_A0_C,safe_A1_C,target_C,pwm,phase,remaining_s,dist_enable,shunt_mask,"
                   "adc_A0,adc_A1,fault"));
  wdt_enable(WDTO_1S);
}
void loop() {
  uint32_t now = millis();
  acquire(now);
  const uint8_t pins[] = {cfg::OK, cfg::CANCEL, cfg::PLUS, cfg::MINUS};
  bool pressed[4];
  for (uint8_t i = 0; i < 4; ++i)
    pressed[i] = buttons[i].update(digitalRead(pins[i]) == LOW, now);
  // Cancel are prioritate inclusiv dacă rămâne apăsat când vine o comandă nouă.
  // O eroare de măsurare închide meniul ca să apară cauza pe LCD.
  if (controller.phase == Phase::ERROR)
    ui.menu = false;
  if (pressed[1])
    ui.button(1, controller, now);
  else if (!buttons[1].raw && !buttons[1].stable)
    for (uint8_t i = 0; i < 4; ++i)
      if (i != 1 && pressed[i])
        ui.button(i, controller, now);
  controller.tick(now);
  applyOutputs(now);
  if (ui.savePending) {
    ui.savePending = false;
    if (!storage.save(controller.settings))
      controller.fail(Fault::EEPROM);
  }
  display(now);
  applyOutputs(millis());
  log(now);
  wdt_reset();
}
