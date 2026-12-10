#include "TimeSync.h"
#include "config.h"

#include <WiFi.h>
#include <time.h>

namespace clockdisplay2 {

void TimeSync::begin() { WiFi.mode(WIFI_OFF); }

void TimeSync::reset() {
  completed = false;
  successful = false;
  state = SyncState::Idle;
  stateStartTime = millis();
}

void TimeSync::requestSync() {
  if (state != SyncState::Idle)
    return;

  completed = false;
  successful = false;

  Serial.println("Starting Wi-Fi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
  state = SyncState::Connecting;
  stateStartTime = millis();
}

void TimeSync::update() {
  switch (state) {
  case SyncState::Idle: {
    break;
  }

  case SyncState::Connecting: {
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("Wi-Fi connected!");
      Serial.println("Requesting NTP time...");

      configTzTime(config::TIMEZONE, config::NTP_SERVER_1,
                   config::NTP_SERVER_2);
      state = SyncState::WaitingForTime;
      stateStartTime = millis();
    } else if (millis() - stateStartTime > 15000) {
      Serial.println("Wi-Fi connection timeout");
      finish(false);
    }

    break;
  }

  case SyncState::WaitingForTime: {
    time_t now;

    time(&now);

    // Check that a valid NTP time has arrived
    if (now > 1700000000) {
      struct tm timeInfo;

      localtime_r(&now, &timeInfo);
      syncedHours = timeInfo.tm_hour;
      syncedMinutes = timeInfo.tm_min;
      syncedSeconds = timeInfo.tm_sec;

      Serial.println("NTP synchronization successful");
      finish(true);
    } else if (millis() - stateStartTime > 15000) {
      Serial.println("NTP synchronization timeout");
      finish(false);
    }

    break;
  }
  }
}

void TimeSync::finish(bool success) {
  successful = success;
  completed = true;

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  Serial.println("Wi-Fi disabled");
  state = SyncState::Idle;
  stateStartTime = millis();
}

bool TimeSync::isComplete() const { return completed; }

bool TimeSync::wasSuccessful() const { return successful; }

bool TimeSync::isBusy() const { return state != SyncState::Idle; }

uint8_t TimeSync::hours() const { return syncedHours; }

uint8_t TimeSync::minutes() const { return syncedMinutes; }

uint8_t TimeSync::seconds() const { return syncedSeconds; }

uint32_t TimeSync::getStateStartTime() const { return stateStartTime; }

} // namespace clockdisplay2