#include "touch_sensor.h"
#include "hardware_config.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Arduino.h>
#endif

namespace input {

TouchSensor::TouchSensor(bool activeHigh, uint32_t debounceMs)
    : activeHigh_(activeHigh),
      debounceMs_(debounceMs),
      lastRawPressed_(false),
      stablePressed_(false),
      lastChangeMs_(0) {}

void TouchSensor::begin() {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  if (led_config::TOUCH_MODULE_VERIFIED) {
    pinMode(led_config::PIN_TOUCH_INPUT_CANDIDATE, INPUT);
  }
#endif
  lastRawPressed_ = false;
  stablePressed_ = false;
  lastChangeMs_ = 0;
}

void TouchSensor::setActiveHigh(bool activeHigh) {
  activeHigh_ = activeHigh;
}

bool TouchSensor::update(bool rawPinState, uint32_t nowMs) {
  const bool rawPressed = activeHigh_ ? rawPinState : !rawPinState;

  if (rawPressed != lastRawPressed_) {
    lastRawPressed_ = rawPressed;
    lastChangeMs_ = nowMs;
  }

  if ((nowMs - lastChangeMs_) >= debounceMs_ && rawPressed != stablePressed_) {
    stablePressed_ = rawPressed;
    if (stablePressed_) {
      return true;  // Single mode-switch event on rising touch edge
    }
  }
  return false;
}

}  // namespace input
