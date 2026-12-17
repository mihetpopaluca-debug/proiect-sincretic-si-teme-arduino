#pragma once
#include <stdint.h>
namespace cfg {
// SW1…SW4 închid către GND. D9 comandă Q1 prin R7. D10/D11 încarcă numai A0.
// Fire la UNO: W10 D9, W13 5V, W17 GND, W28 A0, W30 A1, W32 D10, W35 D11.
// W36 A4/SDA, W37 A5/SCL, W38 D2/OK, W39 D3/Cancel, W40 D4/+, W41 D5/−.
constexpr uint8_t OK = 2, CANCEL = 3, PLUS = 4, MINUS = 5, HEATER = 9, DIST = 10, DIST2 = 11;
// Intervale nominale în ms. Durata reală între două comenzi intră în ecuația PID.
constexpr uint32_t SAMPLE_MS = 100, DISPLAY_MS = 250, LOG_MS = 1000, DEBOUNCE_MS = 35;
// Înainte de măsurări, introdu tensiunea 5V–GND măsurată în mV sub sarcina reală.
// Apoi, cu offsetul zero și fără perturbare, măsoară eroarea la echilibru.
// SENSOR_OFFSET_C = temperatura de referință − temperatura afișată, în °C.
// Recalibrează după trecerea de la versiunea 1.5 la 1.6. Recompilează după editare.
constexpr float ADC_REF_MV = 5000.0f;
constexpr float SENSOR_OFFSET_C = 0.0f;
// Prag software pentru A1. Ambele canale depind de același LM35.
// Siguranța termică independentă și supravegherea rămân necesare.
constexpr float OVERTEMP_C = 75.0f, MAX_SENSOR_C = 100.0f;
// Benzi software la expirarea fazelor. Atingerea fizică a 50 °C se măsoară separat.
constexpr float HEAT_TOL_C = 2.0f, COOL_TOL_C = 2.0f;
constexpr uint32_t SENSOR_STALE_MS = 500;
constexpr uint8_t SETTINGS_VERSION = 2;
// D10 prin R3 = 100 kΩ. D11 prin R4 + R5 = 200 kΩ. În paralel dau 66,67 kΩ.
constexpr float DIST_GAIN = (200000.0f / 3.0f) / (200000.0f / 3.0f + 2200.0f);
inline float disturbanceGain(uint8_t mask) {
  return 1.0f / (1.0f + 2200.0f * ((mask & 1 ? 1.0f/100000.0f : 0.0f) + (mask & 2 ? 1.0f/200000.0f : 0.0f)));
}
} // namespace cfg
