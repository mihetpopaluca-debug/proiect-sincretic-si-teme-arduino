#include "core.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __AVR__
#include <avr/pgmspace.h>
#endif
namespace pidproj {
static float clip(float x, float lo, float hi) {
  return x < lo ? lo : x > hi ? hi : x;
}
bool valid(const Settings &s) {
  return isfinite(s.target) && s.target >= 30 && s.target <= 60 && s.heat >= 10 && s.heat <= 3600 &&
         s.hold >= 10 && s.hold <= 3600 && s.cool >= 10 && s.cool <= 3600 && isfinite(s.kp) &&
         s.kp >= 0 && s.kp <= 255 && isfinite(s.ki) && s.ki >= 0 && s.ki <= 25.5f &&
         isfinite(s.kd) && s.kd >= 0 && s.kd <= 255;
}
float adcTemperature(uint16_t sum16) {
  // ATmega328P: prima tranziție ideală se produce la 0,5 LSB.
  // Media codurilor înmulțită cu pasul ADC dă tensiunea în mV. LM35 are 10 mV/°C.
  const float voltageMv = (float(sum16) / 16.0f) * cfg::ADC_REF_MV / 1024.0f;
  return voltageMv / 10.0f + cfg::SENSOR_OFFSET_C;
}
uint32_t nextRandom(uint32_t &r) {
  if (!r)
    r = 2463534242UL;
  r ^= r << 13;
  r ^= r >> 17;
  r ^= r << 5;
  return r;
}
const char *phaseName(Phase p) {
  switch (p) {
  case Phase::IDLE:
    return "IDLE";
  case Phase::HEAT:
    return "HEAT";
  case Phase::HOLD:
    return "HOLD";
  case Phase::COOL:
    return "COOL";
  case Phase::COMPLETE:
    return "DONE";
  default:
    return "ERROR";
  }
}
const char *faultName(Fault f) {
  switch (f) {
  case Fault::NONE:
    return "NONE";
  case Fault::SENSOR:
    return "SENSOR";
  case Fault::OVERTEMP:
    return "OVERTEMP";
  case Fault::HEAT_TIMEOUT:
    return "HEAT TIME";
  case Fault::COOL_TIMEOUT:
    return "COOL TIME";
  case Fault::CANCELLED:
    return "CANCEL";
  case Fault::STALE:
    return "STALE";
  case Fault::HOT_START:
    return "HOT START";
  case Fault::LCD:
    return "LCD";
  case Fault::EEPROM:
    return "EEPROM";
  case Fault::WATCHDOG:
    return "WATCHDOG";
  case Fault::CONTROL_TIMING:
    return "TIMING";
  default:
    return "HOLD LOST";
  }
}
bool Button::update(bool pressed, uint32_t now) {
  if (pressed != raw) {
    raw = pressed;
    changed = now;
  }
  if (raw != stable && uint32_t(now - changed) >= cfg::DEBOUNCE_MS) {
    stable = raw;
    return stable;
  }
  return false;
}
void PID::reset(float input) {
  integral = 0;
  previous = input;
  derivative = 0;
  initialized = true;
}
uint8_t PID::step(float sp, float input, float dt, const Settings &s, uint8_t maxOutput) {
  if (!isfinite(sp) || !isfinite(input) || !isfinite(dt) || dt <= 0 || dt > 0.5f || !valid(s))
    return 0;
  if (!initialized)
    reset(input);
  // Derivăm măsurarea pentru a evita impulsul la schimbarea țintei. Filtru de 1 s.
  derivative += (dt / (1.0f + dt)) * ((input - previous) / dt - derivative);
  previous = input;
  float e = sp - input, p = s.kp * e, d = s.kd * derivative;
  float candidate = clip(integral + s.ki * e * dt, 0, maxOutput);
  float proposed = p + candidate - d;
  // Când ieșirea atinge o limită, integrăm numai în sensul revenirii.
  if (!((proposed > maxOutput && e > 0) || (proposed < 0 && e < 0)))
    integral = candidate;
  return uint8_t(clip(p + integral - d, 0, maxOutput) + 0.5f);
}
bool Controller::running() const {
  return phase == Phase::HEAT || phase == Phase::HOLD || phase == Phase::COOL;
}
void Controller::fail(Fault f) {
  phase = Phase::ERROR;
  fault = f;
  pwm = 0;
  disturbance = false;
  sink = false;
}
void Controller::idle() {
  phase = Phase::IDLE;
  fault = Fault::NONE;
  pwm = 0;
  disturbance = false;
  sink = false;
  setpoint = measured;
}
void Controller::sample(float a0, float a1, bool ok, uint32_t now) {
  sampleAt = now;
  haveSample = true;
  if (isfinite(a1) && a1 >= cfg::OVERTEMP_C) {
    safety = a1;
    fail(Fault::OVERTEMP);
    return;
  }
  ok = ok && isfinite(a0) && isfinite(a1) && a0 >= 5 && a1 >= 5 && a0 < cfg::MAX_SENSOR_C &&
       a1 < cfg::MAX_SENSOR_C;
  // A0 poate fi redus intenționat. A1 citește același senzor fără șuntul local.
  ok = ok && a0 <= a1 + 2.0f && a0 >= cfg::DIST_GAIN * a1 - 2.0f;
  if (!ok) {
    good = 0;
    pwm = 0;
    if (bad < 3)
      ++bad;
    if (bad >= 3)
      fail(Fault::SENSOR);
    return;
  }
  bad = 0;
  if (good < 3)
    ++good;
  safety = a1;
  if (good == 1)
    measured = a0;
  else
    measured += 0.25f * (a0 - measured);
}
bool Controller::start(uint32_t now) {
  if (phase != Phase::IDLE)
    return false;
  if (!valid(settings)) {
    fail(Fault::EEPROM);
    return false;
  }
  if (!lcdReady) {
    fail(Fault::LCD);
    return false;
  }
  if (!haveSample || good < 3 || uint32_t(now - sampleAt) > cfg::SENSOR_STALE_MS) {
    fail(Fault::SENSOR);
    return false;
  }
  if (safety > 35 || safety >= settings.target - 2) {
    fail(Fault::HOT_START);
    return false;
  }
  phase = Phase::HEAT;
  fault = Fault::NONE;
  phaseAt = controlAt = now;
  baseline = safety;
  setpoint = settings.target;
  pwm = 0;
  disturbance = false;
  sink = false;
  pid.reset(measured);
  holdBad = false;
  rng ^= now;
  if (!rng)
    rng = 1;
  return true;
}
void Controller::cancel() {
  fail(Fault::CANCELLED);
}
void Controller::toggle(uint32_t now) {
  if (!running())
    return;
  disturbance = !disturbance;
  sink = false;
  distAt = now;
  distPeriod = 0;
}
uint16_t Controller::remaining(uint32_t now) const {
  if (!running())
    return 0;
  uint32_t total = uint32_t(phase == Phase::HEAT   ? settings.heat
                            : phase == Phase::HOLD ? settings.hold
                                                   : settings.cool) *
                   1000UL;
  uint32_t e = now - phaseAt;
  return e >= total ? 0 : uint16_t((total - e + 999) / 1000);
}
void Controller::tick(uint32_t now) {
  if (!running()) {
    pwm = 0;
    sink = false;
    return;
  }
  if (!haveSample || uint32_t(now - sampleAt) > cfg::SENSOR_STALE_MS) {
    fail(Fault::STALE);
    return;
  }
  if (bad || good < 3) {
    pwm = 0;
    return;
  }
  if (disturbance && uint32_t(now - distAt) >= distPeriod) {
    sink = uint8_t(nextRandom(rng) & 3);
    distPeriod = 500 + (nextRandom(rng) % 1501);
    distAt = now;
  } else if (!disturbance)
    sink = false;
  uint32_t elapsed = now - phaseAt;
  // Verificăm și ultima citire din HOLD, înainte de trecerea la COOL.
  if (phase == Phase::HOLD && fabsf(measured - settings.target) > 3) {
    if (!holdBad) {
      holdBad = true;
      holdBadAt = now;
    } else if (uint32_t(now - holdBadAt) > 15000) {
      fail(Fault::HOLD_LOST);
      return;
    }
  } else
    holdBad = false;
  if (phase == Phase::HEAT && elapsed >= uint32_t(settings.heat) * 1000UL) {
    if (fabsf(measured - settings.target) > cfg::HEAT_TOL_C) {
      fail(Fault::HEAT_TIMEOUT);
      return;
    }
    phase = Phase::HOLD;
    phaseAt = now;
    elapsed = 0;
    holdBad = false;
  } else if (phase == Phase::HOLD && elapsed >= uint32_t(settings.hold) * 1000UL) {
    phase = Phase::COOL;
    // Înlăturăm imediat comanda din HOLD, chiar între două actualizări PID.
    pwm = 0;
    phaseAt = now;
    elapsed = 0;
    coolStart = safety;
    coolEnd = baseline + 5;
    if (coolEnd >= coolStart)
      coolEnd = coolStart;
    pid.reset(measured);
  } else if (phase == Phase::COOL && elapsed >= uint32_t(settings.cool) * 1000UL) {
    if (safety > coolEnd + cfg::COOL_TOL_C) {
      fail(Fault::COOL_TIMEOUT);
      return;
    }
    phase = Phase::COMPLETE;
    pwm = 0;
    disturbance = false;
    sink = false;
    return;
  }
  if (phase == Phase::COOL) {
    // Răcire pasivă. Becul poate doar încetini pierderea căldurii.
    float fraction = clip(float(elapsed) / (1000.0f * settings.cool), 0, 1);
    float a = coolStart - baseline, b = coolEnd - baseline;
    setpoint = baseline + (a > 0 && b > 0 ? a * powf(b / a, fraction) : b);
  } else
    setpoint = settings.target;
  uint32_t dt = now - controlAt;
  if (dt >= cfg::SAMPLE_MS) {
    controlAt = now;
    if (dt > 500) {
      fail(Fault::CONTROL_TIMING);
      return;
    }
    pwm = pid.step(setpoint, measured, float(dt) / 1000, settings, phase == Phase::COOL ? 128 : 255);
  }
}
void UI::button(uint8_t b, Controller &c, uint32_t now) {
  if (menu) {
    if (b == 1) {
      menu = false;
      return;
    }
    if (b == 0) {
      if (++index == 7) {
        if (valid(draft)) {
          c.settings = draft;
          savePending = true;
        } else
          c.fail(Fault::EEPROM);
        menu = false;
      }
      return;
    }
    int dir = b == 2 ? 1 : -1;
    switch (index) {
    case 0:
      draft.target = clip(draft.target + dir * 0.5f, 30, 60);
      break;
    case 1:
      draft.heat = uint16_t(clip(float(draft.heat) + dir * 10, 10, 3600));
      break;
    case 2:
      draft.hold = uint16_t(clip(float(draft.hold) + dir * 10, 10, 3600));
      break;
    case 3:
      draft.cool = uint16_t(clip(float(draft.cool) + dir * 10, 10, 3600));
      break;
    case 4:
      draft.kp = clip(draft.kp + dir * 0.5f, 0, 255);
      break;
    case 5:
      draft.ki = clip(draft.ki + dir * 0.025f, 0, 25.5f);
      break;
    default:
      draft.kd = clip(draft.kd + dir * 0.25f, 0, 255);
    }
    return;
  }
  if (c.running()) {
    if (b == 1)
      c.cancel();
    else if (b == 0)
      c.toggle(now);
    return;
  }
  if (c.phase == Phase::ERROR || c.phase == Phase::COMPLETE) {
    if (b <= 1)
      c.idle();
    return;
  }
  if (b == 0)
    c.start(now);
  else if (b >= 2) {
    menu = true;
    index = 0;
    draft = c.settings;
  }
}
static void number(char *out, size_t n, float v, uint8_t decimals) {
#ifdef __AVR__
  char temp[14];
  dtostrf(v, 1, decimals, temp);
  snprintf(out, n, "%s", temp);
#else
  snprintf(out, n, "%.*f", decimals, double(v));
#endif
}
void UI::lines(const Controller &c, uint32_t now, char l1[17], char l2[17]) const {
  char a[12], b[12];
  number(a, sizeof(a), c.measured, 1);
  number(b, sizeof(b), c.settings.target, 1); // T_SET rămâne vizibil. Referința COOL apare în jurnal.
  if (menu) {
    const char *names[] = {"T_SET", "t_heat", "t_hold", "t_cool", "Kp", "Ki", "Kd"};
    if (index == 1 || index == 2 || index == 3)
      snprintf(l1, 17, "%s %us", names[index],
               unsigned(index == 1   ? draft.heat
                        : index == 2 ? draft.hold
                                     : draft.cool));
    else {
      number(a, sizeof(a),
             index == 0   ? draft.target
             : index == 4 ? draft.kp
             : index == 5 ? draft.ki
                          : draft.kd,
             index == 5 ? 3 : 2);
      snprintf(l1, 17, "%s %s", names[index], a);
    }
    snprintf(l2, 17, "OK next Cx +/-");
  } else if (c.phase == Phase::ERROR) {
    snprintf(l1, 17, "ERR %s", faultName(c.fault));
    snprintf(l2, 17, "Heater OFF Cx");
  } else if (c.phase == Phase::IDLE) {
    snprintf(l1, 17, "T:%.7sC IDLE", a);
    snprintf(l2, 17, "OK run +/- menu");
  } else if (c.phase == Phase::COMPLETE) {
    snprintf(l1, 17, "DONE T:%.7sC", a);
    snprintf(l2, 17, "Heater OFF Cx");
  } else {
    snprintf(l1, 17, "T:%.5s S:%.5s", a, b);
    snprintf(l2, 17, "%s %04us D%u", phaseName(c.phase), unsigned(c.remaining(now)),
             unsigned(c.disturbance));
  }
}
static void put16(uint8_t *p, uint16_t v) {
  p[0] = uint8_t(v);
  p[1] = uint8_t(v >> 8);
}
static uint16_t get16(const uint8_t *p) {
  return uint16_t(p[0]) | (uint16_t(p[1]) << 8);
}
static void put32(uint8_t *p, uint32_t v) {
  for (uint8_t i = 0; i < 4; ++i)
    p[i] = uint8_t(v >> (8 * i));
}
static uint32_t get32(const uint8_t *p) {
  uint32_t v = 0;
  for (uint8_t i = 0; i < 4; ++i)
    v |= uint32_t(p[i]) << (8 * i);
  return v;
}
static void putfloat(uint8_t *p, float f) {
  static_assert(sizeof(float) == 4, "requires 32-bit float");
  uint32_t v;
  memcpy(&v, &f, 4);
  put32(p, v);
}
static float getfloat(const uint8_t *p) {
  uint32_t v = get32(p);
  float f;
  memcpy(&f, &v, 4);
  return f;
}
uint16_t Store::crc(const uint8_t *p, size_t n) {
  uint16_t c = 0xffff;
  for (size_t i = 0; i < n; ++i) {
    c ^= uint16_t(p[i]) << 8;
    for (uint8_t j = 0; j < 8; ++j)
      c = (c & 0x8000) ? uint16_t((c << 1) ^ 0x1021) : uint16_t(c << 1);
  }
  return c;
}
void Store::encode(const Settings &s, uint32_t seq, uint8_t b[32]) {
  memset(b, 0, 32);
  put16(b, 0x5049);
  b[2] = cfg::SETTINGS_VERSION;
  put32(b + 3, seq);
  putfloat(b + 7, s.target);
  put16(b + 11, s.heat);
  put16(b + 13, s.hold);
  put16(b + 15, s.cool);
  putfloat(b + 17, s.kp);
  putfloat(b + 21, s.ki);
  putfloat(b + 25, s.kd);
  put16(b + 29, crc(b, 29));
  b[31] = 0xa5;
}
bool Store::decode(const uint8_t b[32], Settings &s, uint32_t &seq) {
  if (get16(b) != 0x5049 || b[2] != cfg::SETTINGS_VERSION || b[31] != 0xa5 ||
      get16(b + 29) != crc(b, 29))
    return false;
  seq = get32(b + 3);
  s.target = getfloat(b + 7);
  s.heat = get16(b + 11);
  s.hold = get16(b + 13);
  s.cool = get16(b + 15);
  s.kp = getfloat(b + 17);
  s.ki = getfloat(b + 21);
  s.kd = getfloat(b + 25);
  return valid(s);
}
bool Store::load(Settings &s) {
  uint8_t b[32];
  Settings t;
  uint32_t q;
  active = -1;
  for (uint8_t slot = 0; slot < 2; ++slot) {
    for (uint8_t i = 0; i < 32; ++i)
      b[i] = read(slot * 32 + i);
    if (decode(b, t, q) && (active < 0 || int32_t(q - sequence) > 0)) {
      s = t;
      sequence = q;
      active = slot;
    }
  }
  return active >= 0;
}
bool Store::save(const Settings &s) {
  if (!valid(s))
    return false;
  uint8_t b[32], old[32];
  encode(s, sequence, b);
  if (active >= 0) {
    for (uint8_t i = 0; i < 32; ++i)
      old[i] = read(active * 32 + i);
    if (memcmp(b, old, 32) == 0)
      return true;
  }
  uint8_t slot = active == 0 ? 1 : 0;
  uint32_t next = active < 0 ? 0 : sequence + 1;
  encode(s, next, b);
  // Invalidăm slotul nou înainte de scriere. Marcajul final îl validează ultimul.
  // La întreruperea alimentării rămâne disponibilă înregistrarea anterioară.
  write(slot * 32 + 31, 0);
  for (uint8_t i = 0; i < 31; ++i)
    write(slot * 32 + i, b[i]);
  write(slot * 32 + 31, b[31]);
  for (uint8_t i = 0; i < 32; ++i)
    old[i] = read(slot * 32 + i);
  Settings check;
  uint32_t q;
  if (!decode(old, check, q) || memcmp(old, b, 32))
    return false;
  active = slot;
  sequence = q;
  return true;
}
} // namespace pidproj
