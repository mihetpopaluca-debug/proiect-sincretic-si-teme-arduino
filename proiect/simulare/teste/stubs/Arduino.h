#pragma once
#include <stdint.h>
#include <string.h>
#include <string>
#define LOW 0
#define HIGH 1
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define DEFAULT 1
#define A0 14
#define A1 15
#define F(x) x
#define _BV(x) (1u << (x))
#define WDRF 3
extern uint32_t testMillis;
extern uint8_t modePins[20], inputPins[20], outputPins[20], pwmPins[20];
extern uint16_t adcPins[20];
extern bool illegalD10High;
inline uint32_t millis() { return testMillis; }
inline void pinMode(uint8_t p, uint8_t m) { modePins[p] = m; }
inline int digitalRead(uint8_t p) { return inputPins[p]; }
inline void digitalWrite(uint8_t p, uint8_t v) {
  outputPins[p] = v;
  if ((p == 10 || p == 11) && v == HIGH)
    illegalD10High = true;
}
inline void analogWrite(uint8_t p, uint8_t v) {
  pwmPins[p] = v;
  if ((p == 10 || p == 11) && v)
    illegalD10High = true;
}
inline int analogRead(uint8_t p) { return adcPins[p]; }
inline void analogReference(uint8_t) {}
struct SerialStub {
  void begin(int) {}
  template <typename T> void print(T) {}
  void print(float, int) {}
  template <typename T> void println(T) {}
  void println(float, int) {}
};
extern SerialStub Serial;
