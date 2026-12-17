#include "core.h"
#include <cassert>
#include <iostream>
int main() {
  using namespace pidproj;
  Settings s;
  s.target = 30;
  s.kp = 1;
  s.ki = s.kd = 0;
  assert(valid(s));
  for (int i = 50; i < 1000; i++) {
    const float t = i / 10.0f;
    PID p;
    p.reset(t);
    for (int j = 0; j < 50; j++)
      assert(p.step(30, t, .1f, s) <= 25);
  }
  std::cout
      << "PASS: commissioning gains cap healthy PID command at 25/255 over "
         "valid 5..99.9C inputs. Not a physical power/current guarantee.\n";
}
