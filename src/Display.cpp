#include "Display.h"
#include "config.h"

namespace clockdisplay2 {

void Display::begin() {
  pinMode(config::PIN_DATA, OUTPUT);
  pinMode(config::PIN_CLOCK, OUTPUT);
  pinMode(config::PIN_LATCH, OUTPUT);

  for (uint8_t pin : config::DIGIT_PINS) {
    pinMode(pin, OUTPUT);

    // Common cathode: HIGH disables digit
    digitalWrite(pin, HIGH);
  }
  writeSegments(0);
}

void Display::writeSegments(uint8_t pattern) {
  digitalWrite(config::PIN_LATCH, LOW);
  shiftOut(config::PIN_DATA, config::PIN_CLOCK, MSBFIRST, pattern);
  digitalWrite(config::PIN_LATCH, HIGH);
}

void Display::selectDigit(uint8_t digit) {
  // Disable every digit first
  for (uint8_t pin : config::DIGIT_PINS) {
    digitalWrite(pin, HIGH);
  }

  // Enable selected digit
  digitalWrite(config::DIGIT_PINS[digit], LOW);
}

void Display::update(uint8_t hours, uint8_t minutes) {
  // Convert HH:MM into individual digits
  digits[0] = hours / 10;
  digits[1] = hours % 10;
  digits[2] = minutes / 10;
  digits[3] = minutes % 10;

  // Refresh only when necessary
  uint32_t now = micros();

  if (now - lastRefresh < config::DISPLAY_REFRESH_US) {
    return;
  }

  lastRefresh = now;

  // Turn off all digits before changing segments
  for (uint8_t pin : config::DIGIT_PINS) {
    digitalWrite(pin, HIGH);
  }

  // Get segment pattern
  uint8_t pattern = digitPatterns[digits[currentDigit]];

  // Decimal point after the second digit
  if (currentDigit == 1) {
    pattern |= 0b10000000;
  }

  writeSegments(pattern);

  // Activate current digit
  selectDigit(currentDigit);

  // Move to next digit
  currentDigit = (currentDigit + 1) % 4;
}

} // namespace clockdisplay2