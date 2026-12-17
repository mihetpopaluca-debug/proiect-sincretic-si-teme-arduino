// Doua limite ale versiunii 1.6. Temperaturile sunt sintetice, fara cuantizare ADC.
#include "core.h"
#include <cassert>
#include <iostream>
using namespace pidproj;

static void edge(bool shortHold) {
  Controller x;
  x.settings.target = shortHold ? 50 : 30;
  x.settings.hold = 10;
  x.settings.heat = 240;
  x.settings.cool = 420;
  x.lcdReady = true;
  const float ti = shortHold ? 25 : 27;
  for (unsigned i = 0; i < 3; i++)
    x.sample(ti, ti, true, 100 * i);
  assert(x.start(200));

  int outside = 0;
  // Pas de 100 ms. HEAT 240 s, HOLD 10 s, COOL 420 s.
  for (unsigned t = 0; t <= 6700; t++) {
    float temp = x.settings.target;
    if (t <= 2400)
      temp = ti + (temp - ti) * t / 2400.0f;
    else if (shortHold && t <= 2500)
      temp = 56;
    else if (shortHold)
      temp = 56.0f - 26.0f * (t - 2500) / 4200.0f;
    x.sample(temp, temp, true, 200 + t * 100);
    x.tick(200 + t * 100);
    if (x.phase == Phase::HOLD && x.measured > 53)
      outside++;
  }
  assert(x.phase == Phase::COMPLETE && x.pwm == 0);
  if (shortHold) {
    assert(outside == 97);
    std::cout << "LIMIT,HOLD > 53 C for " << outside << "/100 samples, DONE\n";
  } else {
    assert(x.coolEnd == x.coolStart);
    std::cout << "LIMIT,COOL constant at " << x.coolStart << " C, DONE\n";
  }
}

int main() {
  edge(false);
  edge(true);
}
