#pragma once

#include <Arduino.h>

namespace clockdisplay2 {

class Display {
public:
  void begin();
  void update(uint8_t hours, uint8_t minutes);

private:
  uint8_t currentDigit = 0;
  uint8_t digits[4] = {0, 0, 0, 0};
  uint32_t lastRefresh = 0;

  static constexpr uint8_t digitPatterns[10] = {
      0b00111111, // 0
      0b00000110, // 1
      0b01011011, // 2
      0b01001111, // 3
      0b01100110, // 4
      0b01101101, // 5
      0b01111101, // 6
      0b00000111, // 7
      0b01111111, // 8
      0b01101111  // 9
  };

  void selectDigit(uint8_t digit);
  void writeSegments(uint8_t pattern);
};
} // namespace clockdisplay2