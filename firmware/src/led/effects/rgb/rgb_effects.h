#pragma once

#include <cstdint>
#include "led/engine/IEffect.h"

namespace led_engine {

class RgbEffectsMode : public IEffect {
 public:
  uint8_t id() const override { return 1; }
  const char* name() const override { return "RGB Effects"; }
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  static uint8_t effectCount() { return 8; }
  static const char* effectName(uint8_t effectId);
};

}  // namespace led_engine
