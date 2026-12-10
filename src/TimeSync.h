#pragma once

#include <Arduino.h>

namespace clockdisplay2 {

class TimeSync {
public:
  void begin();
  void reset();
  void requestSync();
  void update();
  bool isComplete() const;
  bool wasSuccessful() const;
  bool isBusy() const;
  uint8_t hours() const;
  uint8_t minutes() const;
  uint8_t seconds() const;
  uint32_t getStateStartTime() const;

private:
  enum class SyncState { Idle, Connecting, WaitingForTime };

  SyncState state = SyncState::Idle;

  uint32_t stateStartTime = 0;
  uint8_t syncedHours = 0;
  uint8_t syncedMinutes = 0;
  uint8_t syncedSeconds = 0;

  bool completed = false;
  bool successful = false;

  void finish(bool success);
};

} // namespace clockdisplay2