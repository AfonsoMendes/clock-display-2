#include "Clock.h"

namespace clockdisplay2 {
void Clock::begin() {
  baseSeconds = 0;
  baseMillis = millis();
}

void Clock::reset() {
  baseSeconds = 0;
  baseMillis = millis();
}

void Clock::setTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {
  baseSeconds = static_cast<uint64_t>(hours) * 3600 +
                static_cast<uint64_t>(minutes) * 60 + seconds;

  baseMillis = millis();
}

void Clock::getTime(uint8_t &hours, uint8_t &minutes, uint8_t &seconds) const {
  uint32_t elapsedMillis = millis() - baseMillis;

  uint64_t totalSeconds = baseSeconds + elapsedMillis / 1000;

  totalSeconds %= 24ULL * 3600ULL;
  hours = totalSeconds / 3600;
  minutes = (totalSeconds / 60) % 60;
  seconds = totalSeconds % 60;
}
} // namespace clockdisplay2