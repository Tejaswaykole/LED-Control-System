#include "pixel_mapping.h"
#include "hardware_config.h"

namespace led_mapping {

PixelMapping::PixelMapping() : profile_(defaultUnverifiedProfile()) {}

CalibrationProfile PixelMapping::defaultUnverifiedProfile() {
  CalibrationProfile profile{};
  profile.totalPixels = led_config::LED_PIXEL_COUNT;
  profile.startReferenceIndex = led_config::LED_START_REFERENCE_INDEX;
  profile.direction = Direction::Clockwise;
  profile.pixelOffset = 0;
  profile.edgeLengths[0] = led_config::ESTIMATED_TOP_PIXELS;
  profile.edgeLengths[1] = led_config::ESTIMATED_RIGHT_PIXELS;
  profile.edgeLengths[2] = led_config::ESTIMATED_BOTTOM_PIXELS;
  profile.edgeLengths[3] = led_config::ESTIMATED_LEFT_PIXELS;
  profile.edgesCalibrated = false;
  return profile;
}

bool PixelMapping::applyCalibration(const CalibrationProfile& profile) {
  if (profile.totalPixels != led_config::LED_PIXEL_COUNT) {
    return false;
  }
  if (profile.startReferenceIndex >= profile.totalPixels) {
    return false;
  }
  if (profile.pixelOffset >= profile.totalPixels) {
    return false;
  }
  uint16_t sum = 0;
  for (uint8_t i = 0; i < 4; ++i) {
    if (profile.edgeLengths[i] == 0) {
      return false;
    }
    sum += profile.edgeLengths[i];
  }
  if (profile.edgesCalibrated && sum != profile.totalPixels) {
    return false;
  }
  profile_ = profile;
  return true;
}

bool PixelMapping::isValidIndex(int32_t logicalIndex) const {
  return logicalIndex >= 0 && logicalIndex < static_cast<int32_t>(profile_.totalPixels);
}

int32_t PixelMapping::toPhysicalIndex(int32_t logicalIndex) const {
  if (!isValidIndex(logicalIndex)) {
    return -1;
  }
  const int32_t total = static_cast<int32_t>(profile_.totalPixels);
  const int32_t anchor =
      (static_cast<int32_t>(profile_.startReferenceIndex) + static_cast<int32_t>(profile_.pixelOffset)) %
      total;

  if (profile_.direction == Direction::Clockwise) {
    return (anchor + logicalIndex) % total;
  }
  return (anchor - (logicalIndex % total) + total) % total;
}

uint16_t PixelMapping::mappedEdgeSum() const {
  return static_cast<uint16_t>(profile_.edgeLengths[0] + profile_.edgeLengths[1] +
                               profile_.edgeLengths[2] + profile_.edgeLengths[3]);
}

uint16_t PixelMapping::unmappedPixelCount() const {
  const uint16_t sum = mappedEdgeSum();
  if (sum >= profile_.totalPixels) {
    return 0;
  }
  return static_cast<uint16_t>(profile_.totalPixels - sum);
}

}  // namespace led_mapping
