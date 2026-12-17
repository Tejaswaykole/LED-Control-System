#pragma once

#include <cstdint>
#include "led/engine/IEffect.h"

namespace led_engine {

struct AmbientThemeSpec {
  uint8_t id;
  const char* name;
  Palette4 palette;
  uint16_t transitionMs;
  uint8_t preferredBrightness;
};

class AmbientThemesMode : public IEffect {
 public:
  AmbientThemesMode();

  uint8_t id() const override { return 5; }
  const char* name() const override { return "Thirty Ambient Color Themes"; }
  void reset() override;
  void render(const EffectContext& ctx, FrameBuffer& out) override;

  void setAutoCycle(bool enabled, uint32_t intervalMs = 18000);
  bool autoCycleEnabled() const { return autoCycle_; }
  uint8_t activeThemeId(uint32_t nowMs, uint8_t requestedId) const;

  static uint8_t themeCount() { return 30; }
  static const AmbientThemeSpec& themeSpec(uint8_t themeId);

 private:
  bool autoCycle_;
  uint32_t cycleIntervalMs_;
  uint32_t cycleStartMs_;
};

}  // namespace led_engine
