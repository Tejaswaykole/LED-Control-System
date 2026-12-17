#pragma once

#include <array>
#include <cstdint>
#include "hardware_config.h"
#include "led/engine/IEffect.h"

namespace led_engine {

class TwinkleStarsMode : public IEffect {
 public:
  TwinkleStarsMode();

  uint8_t id() const override { return 4; }
  const char* name() const override { return "Twinkle Stars"; }
  void reset() override;
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  void setDensity(uint8_t density);
  uint8_t density() const { return density_; }

 private:
  uint8_t density_;
  std::array<uint8_t, led_config::LED_PIXEL_COUNT> phase_;
  std::array<uint8_t, led_config::LED_PIXEL_COUNT> rate_;
  uint32_t lastStepMs_;
};

}  // namespace led_engine
