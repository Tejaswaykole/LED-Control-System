#pragma once

#include <cstdint>

namespace led_driver {

class BrightnessManager {
 public:
  BrightnessManager(uint8_t ceiling, uint8_t defaultTarget);

  void setCeiling(uint8_t ceiling);
  uint8_t ceiling() const { return ceiling_; }

  void setTarget(uint8_t target);
  uint8_t target() const { return target_; }
  uint8_t current() const { return current_; }

  void forceOff();
  bool update(uint32_t nowMs);

 private:
  uint8_t clampToCeiling(uint8_t value) const;

  uint8_t ceiling_;
  uint8_t target_;
  uint8_t current_;
  uint32_t lastRampMs_;
};

}  // namespace led_driver
