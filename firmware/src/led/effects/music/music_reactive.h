#pragma once

#include <cstdint>
#include "led/engine/IEffect.h"

namespace led_engine {

enum class MusicReactiveEffectId : uint8_t {
  VU_METER = 1,
  SOUND_WAVE = 2,
  APPROXIMATE_BEAT_PULSE = 3,
  AMBIENT_AUDIO = 4
};

class MusicReactiveMode : public IEffect {
 public:
  MusicReactiveMode();

  uint8_t id() const override { return 6; }
  const char* name() const override { return "KY-037 Music Reactive Mode"; }
  void reset() override;
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  uint8_t activeEffectId(const EffectContext& ctx) const;
  bool beatDetected() const { return beatPulseLevel_ > 0.25f; }

  static uint8_t effectCount() { return 4; }
  static const char* effectName(uint8_t effectId);

 private:
  float smoothedLevel_;
  float beatPulseLevel_;
  uint32_t lastBeatMs_;
  uint16_t beatCooldownMs_;
};

}  // namespace led_engine
