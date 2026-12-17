#pragma once
struct WireStub {
  bool timeout = false;
  void begin() {}
  void setWireTimeout(unsigned long, bool) {}
  bool getWireTimeoutFlag() { return timeout; }
  void clearWireTimeoutFlag() { timeout = false; }
};
extern WireStub Wire;
