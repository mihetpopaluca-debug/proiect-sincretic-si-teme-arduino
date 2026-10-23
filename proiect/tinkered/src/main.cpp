#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stddef.h>
#include "config.h"

LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

enum Phase : uint8_t {
  PHASE_IDLE = 0,
  PHASE_HEATING,
  PHASE_HOLDING,
  PHASE_COOLING,
  PHASE_COMPLETE,
  PHASE_ERROR
};

enum ErrorCode : uint8_t {
  ERR_NONE = 0,
  ERR_SENSOR_INVALID,
  ERR_OVERTEMP,
  ERR_HEAT_ENDPOINT,
  ERR_HOLD_UNSTABLE,
  ERR_COOL_ENDPOINT,
  ERR_LOOP_STALL,
  ERR_I2C_LCD
};

struct ConfigData {
  float tSet;
  uint16_t tHeating;
  uint16_t tHolding;
  uint16_t tCooling;
  float kp;
  float ki;
  float kd;
};

// Legacy EEPROM format (v1) migration support
struct LegacyConfigV1 {
  uint32_t magic;
  uint8_t version;
  float tSet;
  uint16_t tHeating;
  uint16_t tHolding;
  uint16_t tCooling;
  float kp;
  float ki;
  float kd;
};

struct ConfigRecordV2 {
  uint32_t magic;
  uint8_t version;
  uint8_t length;
  ConfigData cfg;
  uint16_t crc;
};

struct ButtonState {
  uint8_t pin;
  bool stableLevel;
  bool lastReading;
  uint32_t lastChangeMs;
};

enum MenuItem : uint8_t {
  MI_TSET = 0,
  MI_T_HEATING,
  MI_T_HOLDING,
  MI_T_COOLING,
  MI_KP,
  MI_KI,
  MI_KD,
  MI_COUNT
};

ConfigData cfg;
ConfigData editCfg;
ConfigData cfgBeforeEdit;

ButtonState btnOk{PIN_BTN_OK, HIGH, HIGH, 0};
ButtonState btnCancel{PIN_BTN_CANCEL, HIGH, HIGH, 0};
ButtonState btnPlus{PIN_BTN_PLUS, HIGH, HIGH, 0};
ButtonState btnMinus{PIN_BTN_MINUS, HIGH, HIGH, 0};

Phase phase = PHASE_IDLE;
ErrorCode errorCode = ERR_NONE;

bool menuActive = false;
uint8_t menuIndex = 0;

// A0 disturbed control path, A1 safety monitor path
float controlTempC = 25.0f;
float monitorTempC = 25.0f;
float currentTempC = 25.0f; // kept for UI/log compatibility
float targetTempC = 25.0f;

bool controlValid = false;
bool monitorValid = false;
uint32_t lastControlValidMs = 0;
uint32_t lastMonitorValidMs = 0;
uint8_t invalidControlCount = 0;
uint8_t invalidMonitorCount = 0;

uint8_t heaterPwm = 0;
bool disturbanceEnabled = false;
bool shuntActive = false;
uint32_t disturbNextToggleMs = 0;
uint32_t prngState = DISTURB_SEED;

bool heatingWarn = false;
bool holdWarn = false;

uint32_t phaseStartMs = 0;
uint32_t lastPidMs = 0;
uint32_t lastSensorMs = 0;
uint32_t lastLcdMs = 0;
uint32_t lastCsvMs = 0;

float pidI = 0.0f;
float lastInput = 25.0f;

float runStartTemp = 25.0f;
float coolStartTemp = 25.0f;
float coolEndTemp = 25.0f;
uint32_t holdOutOfBandStartMs = 0;

bool csvHeaderSent = false;

bool loopStallLatched = false;
bool i2cFaultLatched = false;
bool lcdAvailable = false;
bool lcdAddrAck = false;

static inline float clampf(float v, float lo, float hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static inline uint16_t clampu16(uint16_t v, uint16_t lo, uint16_t hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

static inline void bumpCounter(uint8_t &c) {
  if (c < 250) c++;
}

uint32_t xorshift32() {
  uint32_t x = prngState;
  if (x == 0) x = DISTURB_SEED;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  if (x == 0) x = 0x1D872B41UL;
  prngState = x;
  return x;
}

uint16_t randRangeU16(uint16_t lo, uint16_t hi) {
  if (hi <= lo) return lo;
  uint32_t r = xorshift32();
  return (uint16_t)(lo + (r % (uint32_t)(hi - lo + 1)));
}

uint16_t crc16Ccitt(const uint8_t *data, size_t len) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < len; i++) {
    crc ^= (uint16_t)data[i] << 8;
    for (uint8_t b = 0; b < 8; b++) {
      if (crc & 0x8000) crc = (uint16_t)((crc << 1) ^ 0x1021);
      else crc <<= 1;
    }
  }
  return crc;
}

void loadDefaults(ConfigData &c) {
  c.tSet = DEF_TSET;
  c.tHeating = DEF_T_HEATING;
  c.tHolding = DEF_T_HOLDING;
  c.tCooling = DEF_T_COOLING;
  c.kp = DEF_KP;
  c.ki = DEF_KI;
  c.kd = DEF_KD;
}

void clampConfig(ConfigData &c) {
  c.tSet = clampf(c.tSet, TSET_MIN, TSET_MAX);
  c.tHeating = clampu16(c.tHeating, TPHASE_MIN_S, TPHASE_MAX_S);
  c.tHolding = clampu16(c.tHolding, TPHASE_MIN_S, TPHASE_MAX_S);
  c.tCooling = clampu16(c.tCooling, TPHASE_MIN_S, TPHASE_MAX_S);
  c.kp = clampf(c.kp, KP_MIN, KP_MAX);
  c.ki = clampf(c.ki, KI_MIN, KI_MAX);
  c.kd = clampf(c.kd, KD_MIN, KD_MAX);
}

bool isRuntimeConfigFinite(const ConfigData &c) {
  return isfinite(c.tSet) && isfinite(c.kp) && isfinite(c.ki) && isfinite(c.kd);
}

bool isConfigInBounds(const ConfigData &c) {
  if (!isRuntimeConfigFinite(c)) return false;
  if (c.tSet < TSET_MIN || c.tSet > TSET_MAX) return false;
  if (c.tHeating < TPHASE_MIN_S || c.tHeating > TPHASE_MAX_S) return false;
  if (c.tHolding < TPHASE_MIN_S || c.tHolding > TPHASE_MAX_S) return false;
  if (c.tCooling < TPHASE_MIN_S || c.tCooling > TPHASE_MAX_S) return false;
  if (c.kp < KP_MIN || c.kp > KP_MAX) return false;
  if (c.ki < KI_MIN || c.ki > KI_MAX) return false;
  if (c.kd < KD_MIN || c.kd > KD_MAX) return false;
  return true;
}

bool decodeRecordV2(const ConfigRecordV2 &rec, ConfigData &out) {
  if (rec.magic != CFG_MAGIC) return false;
  if (rec.version != CFG_VERSION) return false;
  if (rec.length != sizeof(ConfigData)) return false;
  uint16_t expect = crc16Ccitt((const uint8_t *)&rec, offsetof(ConfigRecordV2, crc));
  if (expect != rec.crc) return false;
  if (!isRuntimeConfigFinite(rec.cfg)) return false;
  out = rec.cfg;
  clampConfig(out);
  return isConfigInBounds(out);
}

bool decodeLegacyV1(const LegacyConfigV1 &oldRec, ConfigData &out) {
  if (oldRec.magic != CFG_MAGIC) return false;
  if (oldRec.version != 1) return false;
  if (!isfinite(oldRec.tSet) || !isfinite(oldRec.kp) || !isfinite(oldRec.ki) || !isfinite(oldRec.kd)) return false;
  out.tSet = oldRec.tSet;
  out.tHeating = oldRec.tHeating;
  out.tHolding = oldRec.tHolding;
  out.tCooling = oldRec.tCooling;
  out.kp = oldRec.kp;
  out.ki = oldRec.ki;
  out.kd = oldRec.kd;
  clampConfig(out);
  return isConfigInBounds(out);
}

void saveConfigIfChanged(const ConfigData &newCfg) {
  ConfigRecordV2 rec;
  rec.magic = CFG_MAGIC;
  rec.version = CFG_VERSION;
  rec.length = sizeof(ConfigData);
  rec.cfg = newCfg;
  rec.crc = crc16Ccitt((const uint8_t *)&rec, offsetof(ConfigRecordV2, crc));

  bool changed = false;
  for (uint16_t i = 0; i < sizeof(ConfigRecordV2); i++) {
    if (EEPROM.read(EEPROM_ADDR_CFG + i) != *((const uint8_t *)&rec + i)) {
      changed = true;
      break;
    }
  }
  if (changed) {
    EEPROM.put(EEPROM_ADDR_CFG, rec);
  }
}

void loadConfig() {
  ConfigRecordV2 rec;
  EEPROM.get(EEPROM_ADDR_CFG, rec);

  ConfigData loaded;
  if (decodeRecordV2(rec, loaded)) {
    cfg = loaded;
    return;
  }

  // Graceful migration fallback from previous (v1) record
  LegacyConfigV1 oldRec;
  EEPROM.get(EEPROM_ADDR_CFG, oldRec);
  if (decodeLegacyV1(oldRec, loaded)) {
    cfg = loaded;
    saveConfigIfChanged(cfg); // migrate to v2+crc
    return;
  }

  loadDefaults(cfg);
  clampConfig(cfg);
  saveConfigIfChanged(cfg);
}

const char *phaseName(Phase p) {
  switch (p) {
    case PHASE_IDLE: return "IDLE";
    case PHASE_HEATING: return "HEAT";
    case PHASE_HOLDING: return "HOLD";
    case PHASE_COOLING: return "COOL";
    case PHASE_COMPLETE: return "DONE";
    case PHASE_ERROR: return "ERROR";
    default: return "UNK";
  }
}

void shuntRelease() {
  digitalWrite(PIN_SHUNT_CTRL, LOW); // clear pull-up latch, keep LOW latch
  pinMode(PIN_SHUNT_CTRL, INPUT);    // Hi-Z
  digitalWrite(PIN_SHUNT_CTRL, LOW); // ensure no pull-up
  shuntActive = false;
}

void shuntActivateLow() {
  digitalWrite(PIN_SHUNT_CTRL, LOW); // preload LOW latch before enabling output
  pinMode(PIN_SHUNT_CTRL, OUTPUT);
  shuntActive = true;
}

void stopDisturbance() {
  disturbanceEnabled = false;
  shuntRelease();
}

void setOutputsSafeOff() {
  heaterPwm = 0;
  analogWrite(PIN_HEATER_PWM, 0);
  stopDisturbance();
}

void enterError(ErrorCode e) {
  phase = PHASE_ERROR;
  errorCode = e;
  phaseStartMs = millis();
  setOutputsSafeOff();
}

bool readLm35Pin(uint8_t pin, float &tempC, float &volts, int &raw) {
  raw = analogRead(pin);
  if (raw <= 1 || raw >= 1022) return false;

  volts = (raw * ADC_REF_V) / 1023.0f;
  if (!isfinite(volts) || volts < 0.0f || volts > LM35_SIM_MAX_V) return false;

  tempC = volts / LM35_V_PER_C; // LM35: 10mV/°C
  if (!isfinite(tempC)) return false;
  return true;
}

bool isRunningPhase() {
  return (phase == PHASE_HEATING || phase == PHASE_HOLDING || phase == PHASE_COOLING);
}

bool i2cAck(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission() == 0);
}

void serialHexAddr(uint8_t addr) {
  if (addr < 0x10) Serial.print('0');
  Serial.print(addr, HEX);
}

void startupI2CDiagnostics() {
  Serial.println(F("BOOT"));

#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(25000, true); // 25ms bounded I2C timeout
  Serial.println(F("I2C timeout: enabled"));
#else
  Serial.println(F("I2C timeout: n/a"));
#endif

  Serial.print(F("I2C ACK:"));
  bool anyAck = false;
  for (uint8_t addr = 1; addr < 127; addr++) {
    if (i2cAck(addr)) {
      Serial.print(F(" 0x"));
      serialHexAddr(addr);
      anyAck = true;
    }
  }
  if (!anyAck) {
    Serial.print(F(" none"));
  }
  Serial.println();

  lcdAddrAck = i2cAck(LCD_I2C_ADDR);
  Serial.print(F("LCD@0x"));
  serialHexAddr(LCD_I2C_ADDR);
  Serial.print(F(" ACK="));
  Serial.println(lcdAddrAck ? F("YES") : F("NO"));
}

void startupLcdDiagPage() {
  if (!lcdAvailable) return;

  uint32_t t0 = millis();
  uint16_t counter = 0;
  char line2[17];

  Serial.println(F("LCD DIAG: begin"));
  while ((millis() - t0) < 2000UL) {
    lcd.setCursor(0, 0);
    lcd.print(F("PID ready        "));
    snprintf(line2, sizeof(line2), "count:%5u", counter++);
    lcd.setCursor(0, 1);
    lcd.print(line2);
    for (uint8_t i = strlen(line2); i < 16; i++) lcd.print(' ');

    Serial.print(F("LCD DIAG tick="));
    Serial.println(counter);
    delay(125);
  }
  Serial.println(F("LCD DIAG: end"));
}

void updateSensor() {
  uint32_t now = millis();
  uint32_t gap = now - lastSensorMs;
  if (gap < SENSOR_SAMPLE_MS) return;

  // Detect scheduler/loop stall BEFORE updating sample timestamp
  if (lastSensorMs != 0 && gap > (SENSOR_STALE_TIMEOUT_MS + SENSOR_SAMPLE_MS)) {
    loopStallLatched = true;
    if (phase != PHASE_ERROR) {
      enterError(ERR_LOOP_STALL);
    }
    return;
  }

  lastSensorMs = now;

  float tCtrl = controlTempC, vCtrl = 0.0f;
  float tMon = monitorTempC, vMon = 0.0f;
  int rawCtrl = 0, rawMon = 0;

  bool ctrlOk = readLm35Pin(PIN_TEMP_CTRL_AIN, tCtrl, vCtrl, rawCtrl);
  bool monOk = readLm35Pin(PIN_TEMP_MON_AIN, tMon, vMon, rawMon);

  bool ctrlRangeOk = ctrlOk && (tCtrl >= SENSOR_MIN_C && tCtrl <= SENSOR_MAX_C);
  if (ctrlRangeOk) {
    if (!controlValid) controlTempC = tCtrl;
    else controlTempC = 0.7f * controlTempC + 0.3f * tCtrl;
    currentTempC = controlTempC;
    controlValid = true;
    lastControlValidMs = now;
    invalidControlCount = 0;
  } else {
    controlValid = false;
    bumpCounter(invalidControlCount);
  }

  bool monRangeOk = monOk && (tMon >= SENSOR_MIN_C && tMon <= SENSOR_MAX_C);
  if (monRangeOk) {
    monitorTempC = tMon; // monitor channel remains unfiltered for safety decisions
    monitorValid = true;
    lastMonitorValidMs = now;
    invalidMonitorCount = 0;
  } else {
    monitorValid = false;
    bumpCounter(invalidMonitorCount);
  }

  if (monitorValid && monitorTempC >= OVERTEMP_C && phase != PHASE_ERROR) {
    enterError(ERR_OVERTEMP);
    return;
  }

  if (isRunningPhase() && phase != PHASE_ERROR) {
    bool ctrlStale = (now - lastControlValidMs > SENSOR_STALE_TIMEOUT_MS);
    bool monStale = (now - lastMonitorValidMs > SENSOR_STALE_TIMEOUT_MS);
    bool ctrlFault = (!controlValid) || ctrlStale || (invalidControlCount >= SENSOR_INVALID_LIMIT_RUN);
    bool monFault = (!monitorValid) || monStale || (invalidMonitorCount >= SENSOR_INVALID_LIMIT_RUN);

    if (ctrlFault || monFault) {
      enterError(ERR_SENSOR_INVALID);
      return;
    }
  }
}

bool sensorFreshForStart() {
  uint32_t now = millis();

  bool ctrlFresh = controlValid && ((now - lastControlValidMs) <= SENSOR_STALE_TIMEOUT_MS);
  bool monFresh = monitorValid && ((now - lastMonitorValidMs) <= SENSOR_STALE_TIMEOUT_MS);

  bool ctrlInRange = controlTempC >= SENSOR_MIN_C && controlTempC <= SENSOR_MAX_C;
  bool monInRange = monitorTempC >= SENSOR_MIN_C && monitorTempC <= SENSOR_MAX_C;
  bool monNotOverTemp = monitorTempC < OVERTEMP_C;

  return ctrlFresh && monFresh && ctrlInRange && monInRange && monNotOverTemp;
}

void startRun() {
  if (i2cFaultLatched) {
    enterError(ERR_I2C_LCD);
    return;
  }
  if (loopStallLatched) {
    enterError(ERR_LOOP_STALL);
    return;
  }
  if (!sensorFreshForStart()) {
    if (monitorValid && monitorTempC >= OVERTEMP_C) enterError(ERR_OVERTEMP);
    else enterError(ERR_SENSOR_INVALID);
    return;
  }

  phase = PHASE_HEATING;
  errorCode = ERR_NONE;
  phaseStartMs = millis();

  runStartTemp = monitorTempC;
  targetTempC = runStartTemp;

  pidI = 0.0f;
  lastInput = controlTempC;
  lastPidMs = millis();

  heaterPwm = 0;
  stopDisturbance();
  heatingWarn = false;
  holdWarn = false;
  holdOutOfBandStartMs = 0;
}

void toIdle() {
  phase = PHASE_IDLE;
  errorCode = ERR_NONE;
  phaseStartMs = millis();
  setOutputsSafeOff();
  targetTempC = controlTempC;
  heatingWarn = false;
  holdWarn = false;
  holdOutOfBandStartMs = 0;
}

uint8_t computePid(float setpoint, float input, uint8_t maxOutput) {
  uint32_t now = millis();
  if (now - lastPidMs < PID_SAMPLE_MS) {
    return heaterPwm;
  }

  float dt = (now - lastPidMs) / 1000.0f;
  lastPidMs = now;
  if (dt <= 0.0f) dt = 0.001f;

  float outMax = (float)maxOutput;
  if (outMax < 1.0f) outMax = 1.0f;

  float error = setpoint - input;
  float dInput = (input - lastInput) / dt;
  lastInput = input;

  float pTerm = cfg.kp * error;
  float dTerm = cfg.kd * dInput;

  float unsat = pTerm + pidI - dTerm;
  float out = clampf(unsat, 0.0f, outMax);

  bool allowIntegrate = !((out >= outMax && error > 0.0f) || (out <= 0.0f && error < 0.0f));
  if (allowIntegrate) {
    pidI += cfg.ki * error * dt;
    pidI = clampf(pidI, -outMax, outMax);
  }

  unsat = pTerm + pidI - dTerm;
  out = clampf(unsat, 0.0f, outMax);

  return (uint8_t)(out + 0.5f);
}

void updateStateMachine() {
  uint32_t now = millis();

  if (phase == PHASE_IDLE || phase == PHASE_COMPLETE || phase == PHASE_ERROR) {
    heaterPwm = 0;
    return;
  }

  if (phase == PHASE_HEATING) {
    uint32_t elapsed = now - phaseStartMs;
    uint32_t duration = (uint32_t)cfg.tHeating * 1000UL;
    float prog = (duration == 0) ? 1.0f : clampf((float)elapsed / (float)duration, 0.0f, 1.0f);

    targetTempC = runStartTemp + (cfg.tSet - runStartTemp) * prog;
    heaterPwm = computePid(targetTempC, controlTempC, 255);

    if (!heatingWarn && elapsed > (duration / 2UL)) {
      float expectedRise = 0.3f * (cfg.tSet - runStartTemp);
      if ((monitorTempC - runStartTemp) < expectedRise) heatingWarn = true;
    }

    if (elapsed >= duration) {
      float errMon = fabsf(monitorTempC - cfg.tSet);
      float errCtl = fabsf(controlTempC - cfg.tSet);
      if (errMon > HEAT_END_TOL_C || errCtl > HEAT_END_TOL_C) {
        enterError(ERR_HEAT_ENDPOINT);
        return;
      }
      phase = PHASE_HOLDING;
      phaseStartMs = now;
      holdOutOfBandStartMs = 0;
      holdWarn = false;
    }
    return;
  }

  if (phase == PHASE_HOLDING) {
    uint32_t elapsed = now - phaseStartMs;
    uint32_t duration = (uint32_t)cfg.tHolding * 1000UL;

    targetTempC = cfg.tSet;
    heaterPwm = computePid(targetTempC, controlTempC, 255);

    float absErr = fabsf(monitorTempC - cfg.tSet);
    if (absErr > HOLD_FAIL_ERR_C) {
      if (holdOutOfBandStartMs == 0) holdOutOfBandStartMs = now;
      holdWarn = true;
      if ((now - holdOutOfBandStartMs) >= HOLD_FAIL_TIME_MS) {
        enterError(ERR_HOLD_UNSTABLE);
        return;
      }
    } else {
      holdOutOfBandStartMs = 0;
      holdWarn = false;
    }

    if (elapsed >= duration) {
      phase = PHASE_COOLING;
      phaseStartMs = now;
      coolStartTemp = (monitorTempC > cfg.tSet) ? monitorTempC : cfg.tSet;
      coolEndTemp = runStartTemp + COOL_ENDPOINT_ABOVE_AMBIENT_C;
      if (coolEndTemp > cfg.tSet) coolEndTemp = cfg.tSet;
      if (coolEndTemp < SENSOR_MIN_C) coolEndTemp = SENSOR_MIN_C;
      heaterPwm = 0;
    }
    return;
  }

  if (phase == PHASE_COOLING) {
    uint32_t elapsed = now - phaseStartMs;
    uint32_t duration = (uint32_t)cfg.tCooling * 1000UL;
    float prog = (duration == 0) ? 1.0f : clampf((float)elapsed / (float)duration, 0.0f, 1.0f);

    targetTempC = coolStartTemp + (coolEndTemp - coolStartTemp) * prog; // decreasing trajectory
    heaterPwm = computePid(targetTempC, controlTempC, COOL_HEAT_MAX_PWM);

    if (elapsed >= duration) {
      if (monitorTempC > (coolEndTemp + COOL_END_TOL_C)) {
        enterError(ERR_COOL_ENDPOINT);
        return;
      }
      phase = PHASE_COMPLETE;
      phaseStartMs = now;
      setOutputsSafeOff();
    }
    return;
  }
}

void updateDisturbanceScheduler() {
  uint32_t now = millis();
  bool running = isRunningPhase();

  if (!running || !disturbanceEnabled) {
    shuntRelease();
    return;
  }

  if ((int32_t)(now - disturbNextToggleMs) < 0) return;

  if (shuntActive) {
    shuntRelease();
    disturbNextToggleMs = now + randRangeU16(DISTURB_OFF_MIN_MS, DISTURB_OFF_MAX_MS);
  } else {
    shuntActivateLow();
    disturbNextToggleMs = now + randRangeU16(DISTURB_ON_MIN_MS, DISTURB_ON_MAX_MS);
  }
}

void applyOutputs() {
  analogWrite(PIN_HEATER_PWM, heaterPwm);
  updateDisturbanceScheduler();
}

bool debouncePressed(ButtonState &b) {
  bool reading = (digitalRead(b.pin) == HIGH);
  uint32_t now = millis();

  if (reading != b.lastReading) {
    b.lastReading = reading;
    b.lastChangeMs = now;
  }

  if ((now - b.lastChangeMs) >= BUTTON_DEBOUNCE_MS && b.stableLevel != reading) {
    b.stableLevel = reading;
    // INPUT_PULLUP: LOW means physically pressed
    if (b.stableLevel == LOW) return true;
  }

  return false;
}

void menuAdjust(int8_t dir) {
  switch (menuIndex) {
    case MI_TSET:
      editCfg.tSet += dir * 0.5f;
      editCfg.tSet = clampf(editCfg.tSet, TSET_MIN, TSET_MAX);
      break;
    case MI_T_HEATING: {
      int v = (int)editCfg.tHeating + dir * 5;
      editCfg.tHeating = clampu16((uint16_t)((v < 0) ? 0 : v), TPHASE_MIN_S, TPHASE_MAX_S);
    } break;
    case MI_T_HOLDING: {
      int v = (int)editCfg.tHolding + dir * 5;
      editCfg.tHolding = clampu16((uint16_t)((v < 0) ? 0 : v), TPHASE_MIN_S, TPHASE_MAX_S);
    } break;
    case MI_T_COOLING: {
      int v = (int)editCfg.tCooling + dir * 5;
      editCfg.tCooling = clampu16((uint16_t)((v < 0) ? 0 : v), TPHASE_MIN_S, TPHASE_MAX_S);
    } break;
    case MI_KP:
      editCfg.kp += dir * 0.2f;
      editCfg.kp = clampf(editCfg.kp, KP_MIN, KP_MAX);
      break;
    case MI_KI:
      editCfg.ki += dir * 0.02f;
      editCfg.ki = clampf(editCfg.ki, KI_MIN, KI_MAX);
      break;
    case MI_KD:
      editCfg.kd += dir * 0.2f;
      editCfg.kd = clampf(editCfg.kd, KD_MIN, KD_MAX);
      break;
    default:
      break;
  }
}

void menuEnter() {
  menuActive = true;
  menuIndex = 0;
  cfgBeforeEdit = cfg;
  editCfg = cfg;
}

void menuCancel() {
  menuActive = false;
  editCfg = cfgBeforeEdit;
}

void menuCommit() {
  clampConfig(editCfg);
  cfg = editCfg;
  saveConfigIfChanged(cfg);
  menuActive = false;
}

void handleButtons() {
  bool okPress = debouncePressed(btnOk);
  bool cancelPress = debouncePressed(btnCancel);
  bool plusPress = debouncePressed(btnPlus);
  bool minusPress = debouncePressed(btnMinus);

  if (menuActive) {
    if (plusPress) menuAdjust(+1);
    if (minusPress) menuAdjust(-1);

    if (okPress) {
      menuIndex++;
      if (menuIndex >= MI_COUNT) menuCommit();
    }

    if (cancelPress) menuCancel();
    return;
  }

  if (phase == PHASE_IDLE) {
    if (okPress) {
      startRun();
      return;
    }
    if (plusPress || minusPress) {
      menuEnter();
      return;
    }
  }

  if (isRunningPhase()) {
    if (cancelPress) {
      toIdle();
      return;
    }
    if (okPress) {
      disturbanceEnabled = !disturbanceEnabled;
      disturbNextToggleMs = millis(); // immediate scheduling edge
      if (!disturbanceEnabled) shuntRelease();
      return;
    }
  }

  if (phase == PHASE_COMPLETE) {
    if (okPress || cancelPress) {
      toIdle();
      return;
    }
  }

  if (phase == PHASE_ERROR) {
    if (cancelPress || okPress) {
      toIdle();
      return;
    }
  }
}

void lcdLinePrint(uint8_t row, const char *txt) {
  if (!lcdAvailable) return;
  lcd.setCursor(0, row);
  lcd.print(txt);
  int n = strlen(txt);
  for (int i = n; i < 16; i++) lcd.print(' ');
}

uint32_t phaseRemainingSec() {
  uint32_t now = millis();

  if (phase == PHASE_HEATING) {
    uint32_t duration = (uint32_t)cfg.tHeating * 1000UL;
    uint32_t elapsed = now - phaseStartMs;
    return (elapsed >= duration) ? 0 : ((duration - elapsed) / 1000UL);
  }
  if (phase == PHASE_HOLDING) {
    uint32_t duration = (uint32_t)cfg.tHolding * 1000UL;
    uint32_t elapsed = now - phaseStartMs;
    return (elapsed >= duration) ? 0 : ((duration - elapsed) / 1000UL);
  }
  if (phase == PHASE_COOLING) {
    uint32_t duration = (uint32_t)cfg.tCooling * 1000UL;
    uint32_t elapsed = now - phaseStartMs;
    return (elapsed >= duration) ? 0 : ((duration - elapsed) / 1000UL);
  }

  return 0;
}

void updateDisplay() {
  if (!lcdAvailable) return;

  uint32_t now = millis();
  if (now - lastLcdMs < LCD_UPDATE_MS) return;
  lastLcdMs = now;

  char line1[17];
  char line2[17];
  char v1[10];
  char v2[10];
  char vm[10];

  if (menuActive) {
    switch (menuIndex) {
      case MI_TSET:
        dtostrf(editCfg.tSet, 5, 1, v1);
        snprintf(line1, sizeof(line1), "T_SET:%sC", v1);
        break;
      case MI_T_HEATING:
        snprintf(line1, sizeof(line1), "t_heat:%3us", editCfg.tHeating);
        break;
      case MI_T_HOLDING:
        snprintf(line1, sizeof(line1), "t_hold:%3us", editCfg.tHolding);
        break;
      case MI_T_COOLING:
        snprintf(line1, sizeof(line1), "t_cool:%3us", editCfg.tCooling);
        break;
      case MI_KP:
        dtostrf(editCfg.kp, 5, 2, v1);
        snprintf(line1, sizeof(line1), "Kp:%s", v1);
        break;
      case MI_KI:
        dtostrf(editCfg.ki, 5, 2, v1);
        snprintf(line1, sizeof(line1), "Ki:%s", v1);
        break;
      case MI_KD:
        dtostrf(editCfg.kd, 5, 2, v1);
        snprintf(line1, sizeof(line1), "Kd:%s", v1);
        break;
      default:
        snprintf(line1, sizeof(line1), "Menu");
        break;
    }
    snprintf(line2, sizeof(line2), "OK nxt Cx +/-");
    lcdLinePrint(0, line1);
    lcdLinePrint(1, line2);
    return;
  }

  dtostrf(currentTempC, 5, 1, v1);
  dtostrf(targetTempC, 5, 1, v2);
  dtostrf(monitorTempC, 4, 1, vm);

  if (phase == PHASE_ERROR) {
    const char *e = "UNK";
    if (errorCode == ERR_SENSOR_INVALID) e = "SENSOR";
    else if (errorCode == ERR_OVERTEMP) e = "OVERTMP";
    else if (errorCode == ERR_HEAT_ENDPOINT) e = "HEATEND";
    else if (errorCode == ERR_HOLD_UNSTABLE) e = "HOLDCTL";
    else if (errorCode == ERR_COOL_ENDPOINT) e = "COOLEND";
    else if (errorCode == ERR_LOOP_STALL) e = "STALL";
    else if (errorCode == ERR_I2C_LCD) e = "I2C";

    snprintf(line1, sizeof(line1), "ERROR %s", e);
    snprintf(line2, sizeof(line2), "M:%s C/OK rst", vm);
    lcdLinePrint(0, line1);
    lcdLinePrint(1, line2);
    return;
  }

  if (isRunningPhase()) {
    uint32_t rem = phaseRemainingSec();
    uint8_t mm = rem / 60;
    uint8_t ss = rem % 60;

    bool pageB = ((now / 2000UL) & 0x01U) != 0;
    char warn = (heatingWarn || holdWarn) ? '!' : ' ';

    snprintf(line1, sizeof(line1), "A:%s S:%s", v1, v2);
    if (!pageB) {
      snprintf(line2, sizeof(line2), "%s%c %02u:%02u D%d",
               phaseName(phase), warn, mm, ss, disturbanceEnabled ? 1 : 0);
    } else {
      snprintf(line2, sizeof(line2), "M:%s P:%3u D%d", vm, heaterPwm, disturbanceEnabled ? 1 : 0);
    }

    lcdLinePrint(0, line1);
    lcdLinePrint(1, line2);
    return;
  }

  snprintf(line1, sizeof(line1), "%s T:%s", phaseName(phase), v1);
  snprintf(line2, sizeof(line2), "SP:%s P:%3u D%d", v2, heaterPwm, disturbanceEnabled ? 1 : 0);

  lcdLinePrint(0, line1);
  lcdLinePrint(1, line2);
}

void logCsv() {
  uint32_t now = millis();
  if (!csvHeaderSent) {
    Serial.println(F("time,current_temperature,monitor_temperature,target_temperature,PWM_duty,phase,disturbance,error"));
    csvHeaderSent = true;
  }
  if (now - lastCsvMs < CSV_LOG_MS) return;
  lastCsvMs = now;

  Serial.print(now);
  Serial.print(',');
  Serial.print(currentTempC, 2);
  Serial.print(',');
  Serial.print(monitorTempC, 2);
  Serial.print(',');
  Serial.print(targetTempC, 2);
  Serial.print(',');
  Serial.print(heaterPwm);
  Serial.print(',');
  Serial.print(phaseName(phase));
  Serial.print(',');
  Serial.print(disturbanceEnabled ? 1 : 0);
  Serial.print(',');
  Serial.println((uint8_t)errorCode);
}

void setup() {
  pinMode(PIN_BTN_OK, INPUT_PULLUP);
  pinMode(PIN_BTN_CANCEL, INPUT_PULLUP);
  pinMode(PIN_BTN_PLUS, INPUT_PULLUP);
  pinMode(PIN_BTN_MINUS, INPUT_PULLUP);

  btnOk.stableLevel = btnOk.lastReading = digitalRead(PIN_BTN_OK);
  btnCancel.stableLevel = btnCancel.lastReading = digitalRead(PIN_BTN_CANCEL);
  btnPlus.stableLevel = btnPlus.lastReading = digitalRead(PIN_BTN_PLUS);
  btnMinus.stableLevel = btnMinus.lastReading = digitalRead(PIN_BTN_MINUS);
  btnOk.lastChangeMs = btnCancel.lastChangeMs = btnPlus.lastChangeMs = btnMinus.lastChangeMs = millis();

  pinMode(PIN_HEATER_PWM, OUTPUT);
  analogWrite(PIN_HEATER_PWM, 0);

  shuntRelease(); // startup: release shunt (Hi-Z only, pull-up disabled)

  pinMode(PIN_TEMP_CTRL_AIN, INPUT);
  pinMode(PIN_TEMP_MON_AIN, INPUT);

  Serial.begin(115200);

  Wire.begin();
  startupI2CDiagnostics();

  if (lcdAddrAck) {
    Serial.println(F("LCD INIT: begin"));
    lcd.begin(LCD_COLS, LCD_ROWS);
    Serial.println(F("LCD INIT: begin done"));
    lcd.backlight();
    Serial.println(F("LCD INIT: backlight done"));
    lcdAvailable = true;
  } else {
    i2cFaultLatched = true;
    Serial.println(F("I2C FAULT: LCD address missing, start locked"));
  }

  // Keep all outputs safe during boot diagnostics.
  setOutputsSafeOff();
  startupLcdDiagPage();

  loadConfig();

  float t0, v0, t1, v1;
  int r0, r1;
  bool ok0 = readLm35Pin(PIN_TEMP_CTRL_AIN, t0, v0, r0);
  bool ok1 = readLm35Pin(PIN_TEMP_MON_AIN, t1, v1, r1);

  uint32_t now = millis();

  if (ok0 && t0 >= SENSOR_MIN_C && t0 <= SENSOR_MAX_C) {
    controlTempC = t0;
    currentTempC = t0;
    controlValid = true;
    lastControlValidMs = now;
    invalidControlCount = 0;
  } else {
    controlValid = false;
    invalidControlCount = 1;
  }

  if (ok1 && t1 >= SENSOR_MIN_C && t1 <= SENSOR_MAX_C) {
    monitorTempC = t1;
    monitorValid = true;
    lastMonitorValidMs = now;
    invalidMonitorCount = 0;
  } else {
    monitorValid = false;
    invalidMonitorCount = 1;
  }

  targetTempC = currentTempC;

  phaseStartMs = now;
  lastPidMs = now;
  lastSensorMs = now;
  lastLcdMs = 0;
  lastCsvMs = 0;
}

void loop() {
  updateSensor();
  handleButtons();
  updateStateMachine();
  applyOutputs();
  updateDisplay();
  logCsv();
}
