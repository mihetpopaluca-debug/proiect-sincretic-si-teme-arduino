#pragma once
#include <stdint.h>
struct EEPROMStub {
  uint8_t bytes[1024];
  unsigned writes = 0;
  uint8_t read(uint16_t a) { return bytes[a]; }
  void update(uint16_t a, uint8_t b) {
    if (bytes[a] != b) {
      bytes[a] = b;
      ++writes;
    }
  }
};
extern EEPROMStub EEPROM;
