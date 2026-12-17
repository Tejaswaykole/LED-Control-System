#include "twinkle_stars.h"
#include <cmath>

namespace led_engine {

TwinkleStarsMode::TwinkleStarsMode()
    : density_(72), phase_{}, rate_{}, lastStepMs_(0) {
  reset();
}

void TwinkleStarsMode::reset() {
  uint32_t seed = 0x13579BDFu;
  for (size_t i = 0; i < phase_.size(); ++i) {
    seed = seed * 1664525u + 1013904223u;
    phase_[i] = static_cast<uint8_t>((seed >> 16) & 0xFF);
    rate_[i] = static_cast<uint8_t>(1 + ((seed >> 24) % 4));
  }
  lastStepMs_ = 0;
}

void TwinkleStarsMode::setDensity(uint8_t density) {
  density_ = density;
}

void TwinkleStarsMode::render(const EffectContext& ctx, FrameBuffer& out) {
  const uint32_t stepInterval = 25;
  const bool advance = (ctx.nowMs - lastStepMs_) >= stepInterval;
  if (advance) {
    lastStepMs_ = ctx.nowMs;
  }

  const uint8_t speedScale = static_cast<uint8_t>(1 + (ctx.speed / 64));
  for (uint16_t i = 0; i < ctx.pixelCount; ++i) {
    if (advance) {
      phase_[i] = static_cast<uint8_t>(phase_[i] + rate_[i] * speedScale);
    }
    // Calm night-sky sparse gating based on deterministic per-pixel hash + density
    const bool activeStar = ((i * 37 + 13) & 0xFF) <= density_;
    if (!activeStar) {
      out[i] = {1, 2, 5};
      continue;
    }
    const float s = 0.5f - 0.5f * std::cos(static_cast<float>(phase_[i]) * 0.02454f);
    const uint8_t level = static_cast<uint8_t>(s * 185.0f);
    const RgbColor base = samplePalette(ctx.palette, static_cast<uint8_t>((i * 19) & 0xFF));
    out[i] = scaleColor(base, level);
  }
}

}  // namespace led_engine
