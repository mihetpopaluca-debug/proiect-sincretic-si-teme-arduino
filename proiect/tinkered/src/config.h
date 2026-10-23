#pragma once

#include <Arduino.h>

// Pin map (must match provided mapping exactly)
static const uint8_t PIN_BTN_OK     = 2;
static const uint8_t PIN_BTN_CANCEL = 3;
static const uint8_t PIN_BTN_PLUS   = 4;
static const uint8_t PIN_BTN_MINUS  = 5;
static const uint8_t PIN_HEATER_PWM = 9;
static const uint8_t PIN_SHUNT_CTRL = 10;  // Disturbance shunt: OUTPUT LOW active, INPUT Hi-Z inactive
static const uint8_t PIN_TEMP_CTRL_AIN = A0; // disturbed/control path
static const uint8_t PIN_TEMP_MON_AIN  = A1; // undisturbed/safety monitor path

// LCD
static const uint8_t LCD_I2C_ADDR = 0x27;
static const uint8_t LCD_COLS = 16;
static const uint8_t LCD_ROWS = 2;

// EEPROM config
static const uint32_t CFG_MAGIC = 0x54484541UL; // "THEA"
static const uint8_t  CFG_VERSION = 2;
static const int EEPROM_ADDR_CFG = 0;

// Safety + control timing
static const uint32_t PID_SAMPLE_MS = 500;
static const uint32_t SENSOR_SAMPLE_MS = 200;
static const uint32_t SENSOR_STALE_TIMEOUT_MS = 1200;
static const uint8_t SENSOR_INVALID_LIMIT_RUN = 2;
static const uint32_t LCD_UPDATE_MS = 250;
static const uint32_t CSV_LOG_MS = 1000;

// Disturbance PRNG scheduling (nonblocking)
static const uint32_t DISTURB_SEED = 0xA5A5A5A5UL; // deterministic non-zero
static const uint16_t DISTURB_ON_MIN_MS = 180;
static const uint16_t DISTURB_ON_MAX_MS = 900;
static const uint16_t DISTURB_OFF_MIN_MS = 700;
static const uint16_t DISTURB_OFF_MAX_MS = 2600;

// Button debounce
static const uint32_t BUTTON_DEBOUNCE_MS = 35;

// ADC / LM35 model
static const float ADC_REF_V = 5.0f;
static const float LM35_V_PER_C = 0.010f;
static const float LM35_SIM_MAX_V = 1.50f;  // reject unrealistic simulation voltages

// Temperature safety
static const float SENSOR_MIN_C = 5.0f;
static const float SENSOR_MAX_C = 100.0f;
static const float OVERTEMP_C = 75.0f;

// Three-phase quality checks
static const float HEAT_END_TOL_C = 2.0f;          // symmetric around setpoint
static const float HOLD_FAIL_ERR_C = 3.0f;
static const uint32_t HOLD_FAIL_TIME_MS = 15000;
static const float COOL_END_TOL_C = 2.0f;
static const float COOL_ENDPOINT_ABOVE_AMBIENT_C = 5.0f;
static const uint8_t COOL_HEAT_MAX_PWM = 80;

// Config bounds
static const float TSET_MIN = 30.0f;
static const float TSET_MAX = 60.0f;

static const uint16_t TPHASE_MIN_S = 30;
static const uint16_t TPHASE_MAX_S = 900;

static const float KP_MIN = 0.0f;
static const float KP_MAX = 50.0f;
static const float KI_MIN = 0.0f;
static const float KI_MAX = 10.0f;
static const float KD_MIN = 0.0f;
static const float KD_MAX = 50.0f;

// Defaults
static const float DEF_TSET = 50.0f;
static const uint16_t DEF_T_HEATING = 300;
static const uint16_t DEF_T_HOLDING = 120;
static const uint16_t DEF_T_COOLING = 300;
static const float DEF_KP = 18.0f;
static const float DEF_KI = 0.35f;
static const float DEF_KD = 8.0f;
