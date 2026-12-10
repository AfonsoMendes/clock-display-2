#pragma once

#include <Arduino.h>

namespace clockdisplay2 {
class Button {
public:
  explicit Button(uint8_t pin);

  void begin();

  bool wasPressed();

private:
  uint8_t pin;

  bool lastReading = HIGH;

  bool stableState = HIGH;

  uint32_t lastDebounceTime = 0;
};
} // namespace clockdisplay2