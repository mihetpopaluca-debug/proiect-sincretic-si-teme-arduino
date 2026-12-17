#include "core.h"
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace pidproj;
int tests = 0, failures = 0;
void check(const char *name, bool pass) {
  ++tests;
  if (!pass)
    ++failures;
  std::cout << (pass ? "PASS" : "FAIL") << "," << name << "\n";
}
uint8_t eeprom[64];
int writes = 0, cut = -1;
uint8_t rd(uint16_t a) { return eeprom[a]; }
void wr(uint16_t a, uint8_t v) {
  if (cut >= 0 && writes++ >= cut)
    throw std::runtime_error("power lost");
  if (eeprom[a] != v)
    eeprom[a] = v;
}
void ready(Controller &c, uint32_t at = 0) {
  c.lcdReady = true;
  c.sample(25, 25, true, at);
  c.sample(25, 25, true, at);
  c.sample(25, 25, true, at);
}
int main() {
  Settings s;
  check("settings_default_valid", valid(s));
  s.kp = std::numeric_limits<float>::quiet_NaN();
  check("NaN_rejected", !valid(s));
  s = Settings();
  s.ki = std::numeric_limits<float>::infinity();
  check("infinity_rejected", !valid(s));
  check("ADC_25C_quantization", fabs(adcTemperature(51 * 16) - 25) < 0.25f);
  check("ADC_50C_quantization", fabs(adcTemperature(102 * 16) - 50) < 0.25f);
  check("adc_code_102_center", fabs(adcTemperature(102 * 16) - 49.8046875f) < 0.00001f);
  check("adc_code_102_5_center", fabs(adcTemperature(102 * 16 + 8) - 50.048828125f) < 0.00001f);
  Button b;
  check("bounce_rejected",
        !b.update(true, 0) && !b.update(false, 5) && !b.update(true, 10) && !b.update(false, 20));
  b.update(true, 30);
  check("debounce_exact_boundary",
        !b.update(true, 64) && b.update(true, 65) && !b.update(true, 100));
  b.update(false, 110);
  b.update(false, 145);
  check("release_allows_next_press", !b.update(true, 150) && b.update(true, 185));
  Button br;
  br.update(true, 0xfffffff0UL);
  check("debounce_millis_rollover", br.update(true, uint32_t(0xfffffff0UL + 35UL)));
  uint32_t r = 1;
  unsigned levels = 0;
  bool nonzero = true;
  for (int i = 0; i < 1000; ++i) {
    uint32_t q = nextRandom(r);
    levels |= 1u << (q & 3);
    nonzero &= q != 0;
  }
  check("PRNG_four_levels_nonzero", levels == 15 && nonzero);
  memset(eeprom, 255, 64);
  Store st(rd, wr);
  s = Settings();
  Settings loaded;
  check("blank_EEPROM_defaults_path", !st.load(loaded));
  check("EEPROM_commit", st.save(s));
  Store reboot(rd, wr);
  check("EEPROM_restart_retains",
        reboot.load(loaded) && loaded.target == s.target && loaded.kp == s.kp);
  writes = 0;
  cut = 0;
  bool unchanged = false;
  try {
    unchanged = reboot.save(s);
  } catch (...) {
  }
  cut = -1;
  check("unchanged_settings_no_write", unchanged && writes == 0);
  uint8_t record[32];
  Store::encode(s, 0, record);
  unsigned caught = 0;
  for (int i = 0; i < 32; ++i)
    for (int j = 0; j < 8; ++j) {
      uint8_t x[32];
      memcpy(x, record, 32);
      x[i] ^= 1u << j;
      uint32_t seq;
      if (!Store::decode(x, loaded, seq))
        ++caught;
    }
  check("CRC_all_256_single_bit_corruptions", caught == 256);
  uint8_t pristine[64];
  memcpy(pristine, eeprom, 64);
  bool atomic = true;
  for (int k = 0; k < 33; ++k) {
    memcpy(eeprom, pristine, 64);
    Store x(rd, wr);
    x.load(loaded);
    Settings changed = s;
    changed.target = 55;
    writes = 0;
    cut = k;
    try {
      x.save(changed);
    } catch (...) {
    }
    cut = -1;
    Store y(rd, wr);
    atomic &= y.load(loaded) && (loaded.target == 50 || loaded.target == 55);
  }
  check("EEPROM_33_power_loss_cutpoints", atomic);
  s.kd = std::numeric_limits<float>::quiet_NaN();
  Store::encode(s, 4, record);
  uint32_t seq;
  check("NaN_rejected_even_valid_CRC", !Store::decode(record, loaded, seq));
  Controller c;
  check("startup_outputs_OFF", c.pwm == 0 && !c.sink && !c.disturbance);
  c.start(0);
  check("start_without_sensor_inhibited", c.phase == Phase::ERROR && c.pwm == 0);
  c = Controller();
  ready(c);
  check("healthy_start_HEAT", c.start(0) && c.phase == Phase::HEAT);
  c.sample(25, 25, true, 100);
  c.tick(100);
  check("heater_PWM_nonzero_on_cold_input", c.pwm > 0);
  c.toggle(100);
  bool onSeen = false, offSeen = false;
  for (uint32_t t = 200; t <= 60000; t += 100) {
    c.sample(25, 25, true, t);
    c.tick(t);
    onSeen |= c.sink;
    offSeen |= !c.sink;
  }
  check("OK_enables_PRNG_sink_changes", c.disturbance && onSeen && offSeen);
  c.toggle(60000);
  c.tick(60000);
  check("OK_disables_sink", !c.disturbance && !c.sink);
  c.cancel();
  check("Cancel_latched_OFF",
        c.phase == Phase::ERROR && c.fault == Fault::CANCELLED && c.pwm == 0 && !c.sink);
  c = Controller();
  ready(c);
  c.start(0);
  c.sample(50, 75.1f, true, 100);
  check("undisturbed_A1_overtemp_OFF", c.fault == Fault::OVERTEMP && c.pwm == 0);
  c = Controller();
  ready(c);
  c.start(0);
  c.sample(0, 0, false, 100);
  c.tick(100);
  bool off = c.pwm == 0;
  c.sample(0, 0, false, 200);
  c.sample(0, 0, false, 300);
  check("sensor_fault_first_sample_OFF_then_latch", off && c.fault == Fault::SENSOR);
  c = Controller();
  ready(c);
  c.start(0);
  c.tick(501);
  check("sensor_stale_OFF", c.fault == Fault::STALE && c.pwm == 0);
  c = Controller();
  ready(c);
  c.settings.heat = 10;
  c.start(0);
  c.sample(25, 25, true, 10000);
  c.controlAt = 9900;
  c.tick(10000);
  check("unreachable_target_timeout", c.fault == Fault::HEAT_TIMEOUT && c.pwm == 0);
  c = Controller();
  ready(c);
  c.settings.heat = c.settings.hold = c.settings.cool = 10;
  c.start(0);
  c.sample(50, 50, true, 10000);
  c.measured = 50;
  c.controlAt = 9900;
  c.tick(10000);
  bool hold = c.phase == Phase::HOLD;
  c.sample(50, 50, true, 20000);
  c.controlAt = 19900;
  c.tick(20000);
  bool cool = c.phase == Phase::COOL;
  c.sample(40, 40, true, 30000);
  c.controlAt = 29900;
  c.tick(30000);
  check("HEAT_HOLD_COOL_boundaries", hold && cool);
  check("impossible_cooling_timeout", c.fault == Fault::COOL_TIMEOUT && c.pwm == 0);
  c = Controller();
  ready(c);
  c.settings.heat = c.settings.hold = c.settings.cool = 10;
  c.start(0);
  c.sample(50, 50, true, 10000);
  c.measured = 50;
  c.controlAt = 9900;
  c.tick(10000);
  c.sample(50, 50, true, 20000);
  c.controlAt = 19900;
  c.tick(20000);
  c.sample(30, 30, true, 25000);
  c.controlAt = 24900;
  c.tick(25000);
  check("cool_reference_decreases", c.setpoint > 30 && c.setpoint < 50);
  c.sample(30, 30, true, 30000);
  c.safety = 30; // endpoint=30, from baseline=25
  c.controlAt = 29900;
  c.tick(30000);
  check("successful_complete_OFF", c.phase == Phase::COMPLETE && c.pwm == 0 && !c.sink);
  c = Controller();
  uint32_t start = 0xfffff000UL;
  ready(c, start);
  c.settings.heat = 10;
  c.start(start);
  c.sample(50, 50, true, uint32_t(start + 10000));
  c.measured = 50;
  c.controlAt = uint32_t(start + 9900);
  c.tick(uint32_t(start + 10000));
  check("phase_millis_rollover",
        c.phase == Phase::HOLD && c.remaining(uint32_t(start + 10000)) == 120);
  c = Controller();
  ready(c);
  c.start(0);
  c.sample(25, 25, true, 600);
  c.tick(600);
  check("control_timing_fault", c.fault == Fault::CONTROL_TIMING && c.pwm == 0);
  c = Controller();
  ready(c);
  UI ui;
  ui.button(2, c, 0);
  ui.button(2, c, 1);
  bool edit = ui.menu && ui.draft.target == 50.5f;
  ui.button(1, c, 2);
  check("menu_Cancel_discards", edit && !ui.menu && c.settings.target == 50 && !ui.savePending);
  ui.button(2, c, 3);
  ui.button(2, c, 4);
  for (int i = 0; i < 7; ++i)
    ui.button(0, c, 5 + i);
  check("menu_seven_parameters_commit", !ui.menu && ui.savePending && c.settings.target == 50.5f);
  char l1[17], l2[17];
  ready(c, 1000);
  c.start(1000);
  ui.lines(c, 1000, l1, l2);
  check("LCD_temperature_target_remaining_fit", strlen(l1) <= 16 && strlen(l2) <= 16 &&
                                                    strstr(l1, "T:") && strstr(l1, "S:") &&
                                                    strstr(l2, "0240s"));
  bool lcdAll = true;
  for (int i = 0; i < 7; ++i) {
    ui.menu = true;
    ui.index = i;
    ui.draft = Settings();
    ui.lines(c, 0, l1, l2);
    lcdAll &= strlen(l1) <= 16 && strlen(l2) <= 16;
  }
  check("LCD_all_seven_menu_screens_fit", lcdAll);
  ui = UI();
  c = Controller();
  ui.button(2, c, 0);
  for (int i = 0; i < 7; ++i) {
    ui.button(2, c, 1 + i * 2);
    ui.button(0, c, 2 + i * 2);
  }
  check("menu_edits_each_of_seven_values",
        c.settings.target == 50.5f && c.settings.heat == 250 && c.settings.hold == 130 &&
            c.settings.cool == 430 && c.settings.kp == Settings().kp + .5f && fabs(c.settings.ki - (Settings().ki + .025f)) < 1e-5 &&
            c.settings.kd == Settings().kd + .25f);
  ui = UI();
  ui.menu = true;
  ui.index = 5;
  ui.draft.ki = 0;
  ui.draft.kd = 0;
  for (int i = 0; i < 251; ++i)
    ui.button(2, c, i);
  ui.lines(c, 252, l1, l2);
  check("Ki_6_275_reachable_visible", std::strcmp(l1, "Ki 6.275") == 0);
  ui.index = 6;
  for (int i = 0; i < 75; ++i)
    ui.button(2, c, 253 + i);
  ui.lines(c, 330, l1, l2);
  check("Kd_18_75_reachable_visible", std::strcmp(l1, "Kd 18.75") == 0);
  c = Controller();
  c.settings.hold = 20;
  c.phase = Phase::HOLD;
  c.measured = 55;
  c.good = 3;
  c.haveSample = true;
  c.controlAt = 19990;
  c.sampleAt = 20000;
  c.holdBad = true;
  c.holdBadAt = 4999;
  c.pwm = 225;
  c.tick(20000);
  check("hold_loss_at_phase_boundary", c.fault == Fault::HOLD_LOST && c.pwm == 0);
  c.phase = Phase::HOLD;
  c.fault = Fault::NONE;
  c.measured = 50;
  c.pwm = 225;
  c.tick(20000);
  check("hold_pwm_cleared_between_updates", c.phase == Phase::COOL && c.pwm == 0);
  c = Controller();
  ready(c);
  c.start(0);
  for (uint32_t t = 100; t <= 239900; t += 100) {
    c.sample(25, 25, true, t);
    c.tick(t);
  }
  check("common_cold_reading_remains_full_power", c.pwm == 255 && c.running());
  c.sample(25, 25, true, 240000);
  c.tick(240000);
  check("common_cold_reading_times_out", c.pwm == 0 && c.fault == Fault::HEAT_TIMEOUT);
  s = Settings();
  Store::encode(s, 0, record);
  record[2] = 1;
  uint16_t crc = Store::crc(record, 29);
  record[29] = uint8_t(crc);
  record[30] = uint8_t(crc >> 8);
  check("old_version_rejected_even_valid_CRC", !Store::decode(record, loaded, seq));
  PID pid;
  pid.reset(25);
  s = Settings();
  for (int i = 0; i < 10000; ++i)
    pid.step(60, 25, 0.1f, s);
  check("PID_antiwindup_bounds", pid.integral >= 0 && pid.integral <= 255);
  check("PID_NaN_returns_OFF", pid.step(50, NAN, 0.1f, s) == 0);
  std::cout << "TOTAL," << tests << ",FAILED," << failures << "\n";
  return failures ? 1 : 0;
}
