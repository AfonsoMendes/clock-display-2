#pragma once

#include <Arduino.h>

namespace clockdisplay2 {

class Clock {
public:
  void begin();
  void reset();
  void setTime(uint8_t hours, uint8_t minutes, uint8_t seconds);
  void getTime(uint8_t &hours, uint8_t &minutes, uint8_t &seconds) const;

private:
  uint64_t baseSeconds = 0;
  uint32_t baseMillis = 0;
};
} // namespace clockdisplay2