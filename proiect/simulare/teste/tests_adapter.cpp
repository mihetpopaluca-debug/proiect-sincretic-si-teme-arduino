// Execute actual setup()/loop() with explicit GPIO/LCD/EEPROM test doubles.
// This is NOT AVR emulation, I2C bus simulation, or a physical board test.
#include "Arduino.h"
#include "EEPROM.h"
#include "Wire.h"
#include <iostream>
uint32_t testMillis = 0;
uint8_t modePins[20] = {}, inputPins[20] = {}, outputPins[20] = {}, pwmPins[20] = {};
uint16_t adcPins[20] = {};
bool illegalD10High = false;
SerialStub Serial;
WireStub Wire;
EEPROMStub EEPROM;
#include "adapter.cpp"
int failures = 0;
void check(const char *n, bool p) {
  std::cout << (p ? "PASS" : "FAIL") << ',' << n << '\n';
  if (!p)
    ++failures;
}
void at(uint32_t t) {
  testMillis = t;
  loop();
}
int main() {
  memset(EEPROM.bytes, 255, sizeof(EEPROM.bytes));
  memset(inputPins, 1, sizeof(inputPins));
  adcPins[A0] = adcPins[A1] = 51;
  setup();
  check("adapter_boot_D9_OFF_D10_HiZ",
        pwmPins[9] == 0 && modePins[10] == INPUT && outputPins[10] == LOW && modePins[11] == INPUT && outputPins[11] == LOW);
  at(100);
  at(200);
  at(300);
  inputPins[2] = LOW;
  at(400);
  check("adapter_OK_before_debounce_no_start", controller.phase == Phase::IDLE);
  at(435);
  at(535);
  check("adapter_OK_starts_PWM_D9", controller.phase == Phase::HEAT && pwmPins[9] > 0);
  inputPins[2] = HIGH;
  at(600);
  at(635);
  inputPins[2] = LOW;
  at(700);
  at(735);
  check("adapter_runtime_OK_disturbance_enabled", controller.disturbance);
  bool low = false, low11=false;
  for (uint32_t t = 800; t < 6000; t += 100) {
    at(t);
    low |= modePins[10] == OUTPUT && outputPins[10] == LOW;
    low11 |= modePins[11] == OUTPUT && outputPins[11] == LOW;
  }
  check("adapter_D10_LOW_seen_never_HIGH", low && low11 && !illegalD10High);
  inputPins[3] = LOW;
  at(6000);
  at(6035);
  check("adapter_Cancel_pwm_and_sink_OFF",
        controller.fault == Fault::CANCELLED && pwmPins[9] == 0 && modePins[10] == INPUT && modePins[11] == INPUT);
  controller.idle();
  controller.lcdReady = true;
  controller.good = 3;
  controller.sampleAt = testMillis;
  controller.haveSample = true;
  controller.safety = 25;
  controller.start(testMillis);
  adcPins[A0] = adcPins[A1] = 0;
  at(6200);
  check("adapter_open_sensor_immediate_PWM_OFF", pwmPins[9] == 0);
  at(6300);
  at(6400);
  check("adapter_sensor_fault_latches", controller.fault == Fault::SENSOR);
  controller.idle();
  adcPins[A0] = adcPins[A1] = 51;
  at(6500);
  at(6600);
  at(6700);
  controller.start(testMillis);
  adcPins[A1] = 164;
  at(6800);
  check("adapter_real_A1_high_stops_PWM", controller.fault == Fault::OVERTEMP && pwmPins[9] == 0);
  controller.idle();
  adcPins[A1] = 51;
  at(6900);
  at(7000);
  at(7100);
  controller.lcdReady = true;
  controller.start(testMillis);
  Wire.timeout = true;
  at(7400);
  check("adapter_I2C_timeout_stops_PWM", controller.fault == Fault::LCD && pwmPins[9] == 0);
  controller.idle();
  controller.lcdReady = true;
  controller.good = 3;
  controller.sampleAt = testMillis;
  controller.safety = 25;
  controller.start(testMillis);
  for (auto &b : buttons)
    b = Button();
  inputPins[2] = inputPins[3] = LOW;
  at(7500);
  at(7535);
  check("adapter_simultaneous_Cancel_wins_over_OK",
        controller.fault == Fault::CANCELLED && !controller.disturbance && pwmPins[9] == 0);
  controller = Controller(); ui = UI();
  memset(inputPins, 1, sizeof(inputPins));
  for (auto &b : buttons) b = Button();
  adcPins[A0] = adcPins[A1] = 51;
  controller.lcdReady = true;
  at(7700); at(7800); at(7900);
  controller.start(testMillis);
  Wire.timeout = false;
  lcd.failWrites = true; // I2C NACK/write error with NO Wire timeout.
  at(8200);
  check("adapter_LCD_NACK_without_timeout_stops_PWM", controller.fault == Fault::LCD && pwmPins[9] == 0 && !controller.lcdReady);
  lcd.failWrites = false;
  controller = Controller();
  controller.lcdReady = true;
  ui = UI();
  for (auto &b : buttons) b = Button();
  memset(inputPins, 1, sizeof(inputPins));
  at(8300);
  at(8400);
  at(8500);
  inputPins[3] = LOW;
  at(8600);
  at(8635);
  inputPins[2] = LOW;
  at(8700);
  at(8735);
  at(8835);
  check("held_cancel_blocks_later_OK", controller.phase == Phase::IDLE && pwmPins[9] == 0);
  inputPins[2] = inputPins[3] = HIGH;
  at(8900);
  at(8935);
  inputPins[4] = LOW;
  at(9000);
  at(9035);
  check("menu_opens_after_release", ui.menu);
  adcPins[A1] = 164;
  at(9135); // Eșantionul anterior a fost citit la 9035 ms.
  check("overtemp_dismisses_menu", controller.fault == Fault::OVERTEMP && !ui.menu && pwmPins[9] == 0);
  std::cout << "FAILED," << failures << "\n";
  return failures ? 1 : 0;
}
