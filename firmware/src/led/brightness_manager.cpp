#include "brightness_manager.h"
#include "firmware_config.h"

namespace led_driver {

BrightnessManager::BrightnessManager(uint8_t ceiling, uint8_t defaultTarget)
    : ceiling_(ceiling),
      target_(0),
      current_(fw_config::BRIGHTNESS_STARTUP),
      lastRampMs_(0) {
  target_ = clampToCeiling(defaultTarget);
}

uint8_t BrightnessManager::clampToCeiling(uint8_t value) const {
  return value > ceiling_ ? ceiling_ : value;
}

void BrightnessManager::setCeiling(uint8_t ceiling) {
  ceiling_ = ceiling;
  target_ = clampToCeiling(target_);
  if (current_ > ceiling_) {
    current_ = ceiling_;
  }
}

void BrightnessManager::setTarget(uint8_t target) {
  target_ = clampToCeiling(target);
}

void BrightnessManager::forceOff() {
  target_ = 0;
  current_ = 0;
}

bool BrightnessManager::update(uint32_t nowMs) {
  if (current_ == target_) {
    return false;
  }
  if (nowMs - lastRampMs_ < fw_config::BRIGHTNESS_RAMP_INTERVAL_MS) {
    return false;
  }
  lastRampMs_ = nowMs;

  if (current_ < target_) {
    const uint16_t next = static_cast<uint16_t>(current_) + fw_config::BRIGHTNESS_RAMP_STEP;
    current_ = next > target_ ? target_ : static_cast<uint8_t>(next);
  } else {
    const int16_t next = static_cast<int16_t>(current_) - fw_config::BRIGHTNESS_RAMP_STEP;
    current_ = next < static_cast<int16_t>(target_) ? target_ : static_cast<uint8_t>(next);
  }
  return true;
}

}  // namespace led_driver
