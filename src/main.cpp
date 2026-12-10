#include <Arduino.h>

#include "config.h"

#include "Button.h"
#include "Clock.h"
#include "Display.h"
#include "TimeSync.h"

// ==========================================
// Hardware components
// ==========================================

using namespace clockdisplay2;

Display display;
Clock timer;
Button syncButton(config::PIN_SYNC);
Button resetButton(config::PIN_RESET);
TimeSync timeSync;

void setup() {
  Serial.begin(115200);

  Serial.println();
  Serial.println("Digital Clock Starting...");

  // Initialize hardware
  display.begin();
  timer.begin();
  syncButton.begin();
  resetButton.begin();
  timeSync.begin();

  Serial.println("Initialization complete");
  Serial.println("Starting in counter mode");
}

void loop() {

  // Read buttons
  if (syncButton.wasPressed()) {
    Serial.println("SYNC button pressed");

    if (!timeSync.isBusy()) {
      timeSync.requestSync();
    }
  }

  if (resetButton.wasPressed()) {
    Serial.println("RESET button pressed");
    timer.reset();
    Serial.println("Counter reset");
  }

  // Update synchronization process
  timeSync.update();

  // Apply synchronized time
  if (timeSync.isComplete() && timeSync.wasSuccessful()) {
    timer.setTime(timeSync.hours(), timeSync.minutes(), timeSync.seconds());
    Serial.print("Clock updated successfully ");
    Serial.print((millis() - timeSync.getStateStartTime()));
    Serial.println(" ms ago.");
    timeSync.reset();
  }

  // Obtain current time
  uint8_t hours;
  uint8_t minutes;
  uint8_t seconds;
  timer.getTime(hours, minutes, seconds);

  // Update display
  display.update(hours, minutes);
}
