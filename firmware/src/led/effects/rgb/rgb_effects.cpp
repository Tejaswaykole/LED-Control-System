#include "rgb_effects.h"
#include <cmath>

namespace led_engine {

namespace {
constexpr const char* RGB_EFFECT_NAMES[8] = {
    "Rainbow Cycle",
    "Rainbow Wave",
    "Color Gradient",
    "Color Chase",
    "Running Colors",
    "Smooth Color Transition",
    "Flowing Wave",
    "Multi-Color Animation"};
}  // namespace

const char* RgbEffectsMode::effectName(uint8_t effectId) {
  if (effectId < 1 || effectId > 8) return "Unknown";
  return RGB_EFFECT_NAMES[effectId - 1];
}

void RgbEffectsMode::render(const EffectContext& ctx, FrameBuffer& out) {
  const uint32_t rate = 1 + (ctx.speed / 16);
  const uint32_t phase = (ctx.nowMs * rate) / 40;
  const uint8_t effectId = ctx.subEffectId < 1 || ctx.subEffectId > 8 ? 1 : ctx.subEffectId;

  for (uint16_t i = 0; i < ctx.pixelCount; ++i) {
    switch (effectId) {
      case 1:  // Rainbow cycle
        out[i] = hsvToRgb(static_cast<uint8_t>((phase + i) & 0xFF), 220, 200);
        break;
      case 2:  // Rainbow wave
        out[i] = hsvToRgb(static_cast<uint8_t>((phase + (i * 255) / ctx.pixelCount) & 0xFF), 235, 190);
        break;
      case 3:  // Color gradient
        out[i] = samplePalette(ctx.palette, static_cast<uint8_t>((i * 255) / ctx.pixelCount));
        break;
      case 4: {  // Color chase
        const uint16_t head = static_cast<uint16_t>(phase % ctx.pixelCount);
        const uint16_t dist = static_cast<uint16_t>((i + ctx.pixelCount - head) % ctx.pixelCount);
        const uint8_t level = dist < 8 ? static_cast<uint8_t>(220 - dist * 25) : 12;
        out[i] = scaleColor(ctx.primaryColor, level);
        break;
      }
      case 5: {  // Running colors
        const uint8_t pos = static_cast<uint8_t>(((i * 6) + phase) & 0xFF);
        out[i] = samplePalette(ctx.palette, pos);
        break;
      }
      case 6: {  // Smooth color transition
        const uint8_t pos = static_cast<uint8_t>(phase & 0xFF);
        out[i] = samplePalette(ctx.palette, pos);
        break;
      }
      case 7: {  // Flowing wave
        const float angle = (static_cast<float>(i) * 0.22f) + (static_cast<float>(phase) * 0.08f);
        const uint8_t wave = static_cast<uint8_t>(127.5f + 100.0f * std::sin(angle));
        out[i] = lerpColor(ctx.palette.stops[0], ctx.palette.stops[2], wave);
        break;
      }
      default: {  // 8: Multi-color animation
        const uint8_t band = static_cast<uint8_t>(((i / 4) + (phase / 6)) % 4);
        out[i] = scaleColor(ctx.palette.stops[band], 190);
        break;
      }
    }
  }
}

}  // namespace led_engine
