#include "music_reactive.h"
#include <cmath>

namespace led_engine {

namespace {
constexpr const char* MUSIC_EFFECT_NAMES[4] = {
    "VU Meter",
    "Sound Wave",
    "Approximate Beat Pulse",
    "Ambient Audio"};
}  // namespace

MusicReactiveMode::MusicReactiveMode()
    : smoothedLevel_(0.0f),
      beatPulseLevel_(0.0f),
      lastBeatMs_(0),
      beatCooldownMs_(220) {}

void MusicReactiveMode::reset() {
  smoothedLevel_ = 0.0f;
  beatPulseLevel_ = 0.0f;
  lastBeatMs_ = 0;
}

const char* MusicReactiveMode::effectName(uint8_t effectId) {
  if (effectId < 1 || effectId > 4) return "Unknown";
  return MUSIC_EFFECT_NAMES[effectId - 1];
}

uint8_t MusicReactiveMode::activeEffectId(const EffectContext& ctx) const {
  if (!ctx.musicAutoCycle) {
    return (ctx.subEffectId >= 1 && ctx.subEffectId <= 4) ? ctx.subEffectId : 1;
  }
  const uint32_t intervalMs =
      static_cast<uint32_t>(ctx.musicCycleIntervalSec < 5 ? 5 : ctx.musicCycleIntervalSec) * 1000u;
  return static_cast<uint8_t>(((ctx.nowMs / intervalMs) % 4) + 1);
}

void MusicReactiveMode::render(const EffectContext& ctx, FrameBuffer& out) {
  // Safe neutral ambient fallback if microphone input is unavailable or invalid
  if (!ctx.audioValid) {
    const float breathe = 0.35f + 0.15f * std::sin(static_cast<float>(ctx.nowMs) * 0.0015f);
    const RgbColor calm = scaleColor({30, 80, 120}, static_cast<uint8_t>(breathe * 160.0f));
    for (uint16_t i = 0; i < ctx.pixelCount; ++i) {
      out[i] = calm;
    }
    return;
  }

  // Normalize filtered audio amplitude from Ky037Audio (0.0 .. 1.0)
  const float norm = ctx.audio.aboveNoiseThreshold
                         ? std::fmin(1.0f, ctx.audio.filteredAmplitude / 900.0f)
                         : 0.0f;
  smoothedLevel_ = smoothedLevel_ * 0.80f + norm * 0.20f;

  // Approximate beat/peak detection with cooldown (not a frequency-spectrum claim)
  if (ctx.audio.aboveNoiseThreshold && norm > 0.55f &&
      (ctx.nowMs - lastBeatMs_) >= beatCooldownMs_) {
    lastBeatMs_ = ctx.nowMs;
    beatPulseLevel_ = 1.0f;
  } else {
    beatPulseLevel_ *= 0.88f;
  }

  const uint8_t effectId = activeEffectId(ctx);
  const uint16_t N = ctx.pixelCount;

  switch (effectId) {
    case 1: {  // A. VU Meter (symmetric fill around perimeter)
      const uint16_t litCount = static_cast<uint16_t>(smoothedLevel_ * static_cast<float>(N));
      for (uint16_t i = 0; i < N; ++i) {
        if (i < litCount) {
          const uint8_t pos = static_cast<uint8_t>((i * 255) / N);
          out[i] = scaleColor(samplePalette(ctx.palette, pos), 190);
        } else {
          out[i] = {2, 4, 8};
        }
      }
      break;
    }
    case 2: {  // B. Sound Wave (flowing wave modulated by amplitude)
      const float t = static_cast<float>(ctx.nowMs) * 0.004f;
      for (uint16_t i = 0; i < N; ++i) {
        const float w = 0.5f + 0.5f * std::sin(t + static_cast<float>(i) * 0.22f);
        const uint8_t level = static_cast<uint8_t>((0.15f + 0.85f * smoothedLevel_) * w * 200.0f);
        out[i] = scaleColor(ctx.primaryColor, level);
      }
      break;
    }
    case 3: {  // C. Approximate Beat Pulse (soft pulse on amplitude peaks)
      const uint8_t level = static_cast<uint8_t>(25.0f + beatPulseLevel_ * 175.0f);
      const RgbColor col = lerpColor(ctx.palette.stops[0], ctx.palette.stops[2],
                                     static_cast<uint8_t>(beatPulseLevel_ * 255.0f));
      for (uint16_t i = 0; i < N; ++i) {
        out[i] = scaleColor(col, level);
      }
      break;
    }
    default: {  // D. Ambient Audio (subtle ambient color/brightness shift)
      const uint8_t pos = static_cast<uint8_t>(smoothedLevel_ * 255.0f);
      const uint8_t level = static_cast<uint8_t>(80.0f + smoothedLevel_ * 100.0f);
      for (uint16_t i = 0; i < N; ++i) {
        out[i] = scaleColor(samplePalette(ctx.palette, pos), level);
      }
      break;
    }
  }
}

}  // namespace led_engine
