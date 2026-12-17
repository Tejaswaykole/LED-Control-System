#pragma once

#include <cstdint>
#include "led/engine/IEffect.h"

namespace led_engine {

struct IndoorSceneSpec {
  uint8_t id;
  const char* name;
  Palette4 palette;
  uint8_t defaultSpeed;
  uint8_t preferredBrightness;
  uint16_t transitionMs;
};

class IndoorShowsMode : public IEffect {
 public:
  uint8_t id() const override { return 2; }
  const char* name() const override { return "Decorative Indoor Light Shows"; }
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  static uint8_t sceneCount() { return 10; }
  static const IndoorSceneSpec& sceneSpec(uint8_t sceneId);
};

}  // namespace led_engine
