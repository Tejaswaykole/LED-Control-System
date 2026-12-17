#include "led_driver.h"
#include "firmware_config.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Adafruit_NeoPixel.h>
// NOTE: Driver instantiation is gated by led_config::LED_HARDWARE_VERIFIED.
// Do NOT assume NEO_GRB or NEO_KHZ800 until physical strip chipset & voltage are verified.
#endif

namespace led_driver {

SafeLedDriver::SafeLedDriver() : initialized_(false), brightness_(0), buffer_{} {}

bool SafeLedDriver::begin() {
  clearAll();
  brightness_ = fw_config::BRIGHTNESS_STARTUP;
  initialized_ = true;

#if defined(ARDUINO) && !defined(UNIT_TEST)
  // Physical output remains disarmed until LED_HARDWARE_VERIFIED == true in hardware_config.h.
  if (led_config::LED_HARDWARE_VERIFIED) {
    // Hardware driver initialization goes here once chipset/color order are confirmed in Phase 3.
  }
#endif
  show();
  return initialized_;
}

void SafeLedDriver::setBrightness(uint8_t brightness) {
  brightness_ = brightness > fw_config::BRIGHTNESS_MAX_CEILING
                    ? fw_config::BRIGHTNESS_MAX_CEILING
                    : brightness;
}

bool SafeLedDriver::setPixel(int32_t index, uint8_t r, uint8_t g, uint8_t b) {
  if (index < 0 || index >= static_cast<int32_t>(led_config::LED_PIXEL_COUNT)) {
    return false;
  }
  buffer_[static_cast<size_t>(index)] = {r, g, b};
  return true;
}

bool SafeLedDriver::getPixel(int32_t index, RgbColor& outColor) const {
  if (index < 0 || index >= static_cast<int32_t>(led_config::LED_PIXEL_COUNT)) {
    return false;
  }
  outColor = buffer_[static_cast<size_t>(index)];
  return true;
}

void SafeLedDriver::clearAll() {
  for (auto& px : buffer_) {
    px = {0, 0, 0};
  }
}

void SafeLedDriver::show() {
  if (!initialized_) {
    return;
  }
  if (!led_config::LED_HARDWARE_VERIFIED) {
    // Safe dry-run mode: buffer updates are tracked in memory without energizing unverified hardware.
    return;
  }
}

void SafeLedDriver::applyValidationPattern(ValidationPattern pattern, uint16_t activePixelIndex) {
  clearAll();
  switch (pattern) {
    case ValidationPattern::AllOff:
      break;
    case ValidationPattern::SinglePixelTest: {
      const uint16_t safeIndex = activePixelIndex % led_config::LED_PIXEL_COUNT;
      setPixel(safeIndex, 0, 48, 64);  // Low-brightness cyan for safe visual verification
      break;
    }
    case ValidationPattern::LowBrightnessSolid:
      for (uint16_t i = 0; i < led_config::LED_PIXEL_COUNT; ++i) {
        setPixel(i, 12, 24, 32);  // Low-current test tint (avoids full-white surge)
      }
      break;
    case ValidationPattern::PixelCountVerify:
      // Light first pixel (0), reference start (LED 7), and last pixel (91)
      setPixel(0, 0, 64, 0);
      setPixel(led_config::LED_START_REFERENCE_INDEX, 64, 48, 0);
      setPixel(led_config::LED_PIXEL_COUNT - 1, 64, 0, 32);
      break;
  }
  show();
}

}  // namespace led_driver
