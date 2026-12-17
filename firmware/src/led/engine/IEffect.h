#pragma once

#include <array>
#include <cstdint>
#include "hardware_config.h"
#include "led/palettes/color_palettes.h"
#include "sensors/ky037_audio.h"

namespace led_engine {

using FrameBuffer = std::array<RgbColor, led_config::LED_PIXEL_COUNT>;

struct EffectContext {
  uint32_t nowMs;
  uint32_t dtMs;
  uint16_t pixelCount;
  uint8_t speed;
  uint8_t subEffectId;
  RgbColor primaryColor;
  Palette4 palette;
  sensors::AudioTelemetry audio;
  bool audioValid;
  bool musicAutoCycle;
  uint16_t musicCycleIntervalSec;
  uint8_t musicSensitivity;
  uint16_t musicNoiseThreshold;
};

class IEffect {
 public:
  virtual ~IEffect() = default;
  virtual uint8_t id() const = 0;
  virtual const char* name() const = 0;
  virtual void reset() {}
  virtual void render(const EffectContext& ctx, FrameBuffer& out) = 0;
};

}  // namespace led_engine
