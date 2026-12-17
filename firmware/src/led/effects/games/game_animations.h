#pragma once

#include <cstdint>
#include "led/engine/IEffect.h"

namespace led_engine {

class GameAnimationsMode : public IEffect {
 public:
  GameAnimationsMode();

  uint8_t id() const override { return 3; }
  const char* name() const override { return "Ten Game-Inspired Animations"; }
  void reset() override;
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  void setAutoCycle(bool enabled, uint32_t intervalMs = 18000);
  bool autoCycleEnabled() const { return autoCycle_; }
  uint8_t activeAnimationId(uint32_t nowMs, uint8_t requestedId) const;

  static uint8_t animationCount() { return 10; }
  static const char* animationName(uint8_t animId);

 private:
  bool autoCycle_;
  uint32_t cycleIntervalMs_;
  uint32_t cycleStartMs_;
};

}  // namespace led_engine
