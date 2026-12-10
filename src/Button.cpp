#include "Button.h"
#include "config.h"

namespace clockdisplay2 {
Button::Button(uint8_t buttonPin) : pin(buttonPin) {}

void Button::begin() {
  pinMode(pin, INPUT_PULLUP);

  stableState = digitalRead(pin);
  lastReading = stableState;
}

bool Button::wasPressed() {
  bool reading = digitalRead(pin);

  bool pressed = false;

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime >= config::BUTTON_DEBOUNCE_MS) {
    if (reading != stableState) {
      stableState = reading;

      // Active LOW
      if (stableState == LOW) {
        pressed = true;
      }
    }
  }

  lastReading = reading;

  return pressed;
}
} // namespace clockdisplay2