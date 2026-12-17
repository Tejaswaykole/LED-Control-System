#pragma once

#include <cstdint>

namespace led_mapping {

enum class Direction : uint8_t {
  Clockwise = 0,
  CounterClockwise = 1
};

struct CalibrationProfile {
  uint16_t totalPixels;
  uint16_t startReferenceIndex;  // Default: LED 7 near middle of top edge
  Direction direction;
  uint16_t pixelOffset;
  uint16_t edgeLengths[4];       // Unverified estimate: {15, 30, 15, 30} = 90 (+2 unconfirmed)
  bool edgesCalibrated;          // False until physical sequential test locates all 92 pixels
};

class PixelMapping {
 public:
  PixelMapping();

  static CalibrationProfile defaultUnverifiedProfile();

  bool applyCalibration(const CalibrationProfile& profile);
  const CalibrationProfile& profile() const { return profile_; }

  bool isValidIndex(int32_t logicalIndex) const;
  int32_t toPhysicalIndex(int32_t logicalIndex) const;
  uint16_t mappedEdgeSum() const;
  uint16_t unmappedPixelCount() const;

 private:
  CalibrationProfile profile_;
};

}  // namespace led_mapping
