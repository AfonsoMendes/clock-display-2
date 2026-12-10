#pragma once

#include "local/config.h"
#include <Arduino.h>

namespace clockdisplay2::config {

// Wi-Fi configuration
constexpr const char *WIFI_SSID = local::WIFI_SSID;
constexpr const char *WIFI_PASSWORD = local::WIFI_PASSWORD;

// NTP servers
constexpr const char *NTP_SERVER_1 = "pool.ntp.org";
constexpr const char *NTP_SERVER_2 = "time.google.com";

// Lisbon timezone:
// Western European Time / Western European Summer Time
constexpr const char *TIMEZONE = "WET0WEST,M3.5.0/1,M10.5.0/2";

// 74HC595 pins
constexpr uint8_t PIN_DATA = D0;
constexpr uint8_t PIN_LATCH = D1;
constexpr uint8_t PIN_CLOCK = D2;

// Display digit selection
constexpr uint8_t DIGIT_PINS[4] = {D3, D4, D5, D7};

// Buttons
constexpr uint8_t PIN_SYNC = D9;
constexpr uint8_t PIN_RESET = D10;

// Display configuration
constexpr uint32_t DISPLAY_REFRESH_US = 2000;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 40;

} // namespace clockdisplay2::config