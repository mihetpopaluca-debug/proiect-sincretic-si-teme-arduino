#pragma once
#include "config.h"
#include <stddef.h>
namespace pidproj {
enum class Phase : uint8_t { IDLE, HEAT, HOLD, COOL, COMPLETE, ERROR };
enum class Fault : uint8_t {
  NONE,
  SENSOR,
  OVERTEMP,
  HEAT_TIMEOUT,
  COOL_TIMEOUT,
  CANCELLED,
  STALE,
  HOT_START,
  LCD,
  EEPROM,
  WATCHDOG,
  CONTROL_TIMING,
  HOLD_LOST
};
struct Settings {
  // Parametri de pornire din model. Confirmă-i în meniu înaintea fiecărei probe.
  // Ținta în °C și duratele în secunde se pot modifica numai în repaus.
  float target = 50;
  uint16_t heat = 240, hold = 120, cool = 420;
  // Kp reacționează imediat la eroare [trepte PWM/°C].
  // Ki acumulează eroarea persistentă [trepte PWM/(°C·s)].
  // Kd frânează creșterea rapidă [trepte PWM·s/°C]. Aceste valori sunt provizorii.
  float kp = 94.5f, ki = 6.275f, kd = 18.75f;
};
bool valid(const Settings &);
float adcTemperature(uint16_t sum16);
uint32_t nextRandom(uint32_t &);
const char *phaseName(Phase);
const char *faultName(Fault);
struct Button {
  bool raw = false, stable = false;
  uint32_t changed = 0;
  bool update(bool pressed, uint32_t now);
};
struct PID {
  float integral = 0, previous = 0, derivative = 0;
  bool initialized = false;
  void reset(float input);
  uint8_t step(float sp, float input, float dt, const Settings &, uint8_t maxOutput = 255);
};
struct Controller {
  Settings settings;
  Phase phase = Phase::IDLE;
  Fault fault = Fault::NONE;
  float measured = 0, safety = 0, setpoint = 0, baseline = 0, coolStart = 0, coolEnd = 0;
  uint8_t pwm = 0, good = 0, bad = 0;
  bool disturbance = false, haveSample = false, lcdReady = false;
  uint8_t sink = 0; // Mască pseudoaleatoare 0…3. Bitul 0 activează D10, bitul 1 D11.
  uint32_t phaseAt = 0, sampleAt = 0, controlAt = 0, distAt = 0, distPeriod = 500,
           rng = 2463534242UL, holdBadAt = 0;
  bool holdBad = false;
  PID pid;
  bool running() const;
  void fail(Fault f);
  void idle();
  void sample(float a0, float a1, bool electricalValid, uint32_t now);
  bool start(uint32_t now);
  void cancel();
  void toggle(uint32_t now);
  void tick(uint32_t now);
  uint16_t remaining(uint32_t now) const;
};
struct UI {
  bool menu = false;
  uint8_t index = 0;
  Settings draft;
  void button(uint8_t which, Controller &, uint32_t now); // 0 OK, 1 Cancel, 2 plus, 3 minus
  void lines(const Controller &, uint32_t now, char line1[17], char line2[17]) const;
  bool savePending = false;
};
using ReadByte = uint8_t (*)(uint16_t);
using WriteByte = void (*)(uint16_t, uint8_t);
struct Store {
  ReadByte read;
  WriteByte write;
  int8_t active = -1;
  uint32_t sequence = 0;
  Store(ReadByte r, WriteByte w) : read(r), write(w) {}
  bool load(Settings &);
  bool save(const Settings &);
  static uint16_t crc(const uint8_t *, size_t);
  static void encode(const Settings &, uint32_t, uint8_t[32]);
  static bool decode(const uint8_t[32], Settings &, uint32_t &);
};
} // namespace pidproj
