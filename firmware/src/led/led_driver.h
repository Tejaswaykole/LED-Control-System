#pragma once

#include <array>
#include <cstdint>
#include "hardware_config.h"

namespace led_driver {

struct RgbColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

enum class ValidationPattern : uint8_t {
  AllOff = 0,
  SinglePixelTest = 1,
  LowBrightnessSolid = 2,
  PixelCountVerify = 3
};

class SafeLedDriver {
 public:
  SafeLedDriver();

  bool begin();
  bool isInitialized() const { return initialized_; }
  bool isHardwareOutputArmed() const { return led_config::LED_HARDWARE_VERIFIED; }

  uint16_t pixelCount() const { return led_config::LED_PIXEL_COUNT; }
  void setBrightness(uint8_t brightness);
  uint8_t brightness() const { return brightness_; }

  bool setPixel(int32_t index, uint8_t r, uint8_t g, uint8_t b);
  bool getPixel(int32_t index, RgbColor& outColor) const;
  void clearAll();
  void show();

  // Phase 3 hardware validation helpers (no 6-mode lighting engine)
  void applyValidationPattern(ValidationPattern pattern, uint16_t activePixelIndex);

 private:
  bool initialized_;
  uint8_t brightness_;
  std::array<RgbColor, led_config::LED_PIXEL_COUNT> buffer_;
};

}  // namespace led_driver
