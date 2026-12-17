#pragma once
#include <string>
struct hd44780_I2Cexp {
  std::string lines[2] = {std::string(16, ' '), std::string(16, ' ')};
  uint8_t row = 0, col = 0;
  bool failWrites = false;
  int begin(int, int) { return 0; }
  void backlight() {}
  int setCursor(uint8_t c, uint8_t r) {
    if (failWrites)
      return -1;
    col = c;
    row = r;
    return 0;
  }
  size_t write(char c) {
    if (failWrites)
      return 0;
    if (row < 2 && col < 16)
      lines[row][col++] = c;
    return 1;
  }
  size_t print(const char *s) {
    size_t n = 0;
    while (*s) {
      if (write(*s++) != 1)
        break;
      ++n;
    }
    return n;
  }
};
