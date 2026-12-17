#include "indoor_shows.h"
#include <cmath>

namespace led_engine {

namespace {
constexpr IndoorSceneSpec INDOOR_SCENES[10] = {
    {1, "Warm Sunset", {{{255, 94, 58}, {255, 149, 0}, {255, 204, 128}, {180, 60, 40}}}, 90, 150, 700},
    {2, "Ocean Calm", {{{14, 116, 144}, {56, 189, 248}, {15, 23, 42}, {34, 211, 238}}}, 80, 140, 800},
    {3, "Northern Glow", {{{16, 185, 129}, {45, 212, 191}, {99, 102, 241}, {6, 78, 59}}}, 95, 145, 750},
    {4, "Fireplace Glow", {{{234, 88, 12}, {245, 158, 11}, {180, 40, 10}, {251, 191, 36}}}, 110, 135, 500},
    {5, "Aurora Flow", {{{52, 211, 153}, {56, 189, 248}, {168, 85, 247}, {30, 41, 59}}}, 85, 150, 800},
    {6, "Moonlight", {{{148, 163, 184}, {203, 213, 225}, {51, 65, 85}, {100, 116, 139}}}, 60, 120, 900},
    {7, "Soft Candle", {{{251, 191, 36}, {245, 158, 11}, {146, 64, 14}, {254, 243, 199}}}, 75, 125, 650},
    {8, "Dreamy Purple", {{{168, 85, 247}, {236, 72, 153}, {76, 29, 149}, {192, 132, 252}}}, 80, 140, 750},
    {9, "Forest Atmosphere", {{{34, 197, 94}, {20, 83, 45}, {132, 204, 22}, {6, 78, 59}}}, 70, 135, 800},
    {10, "Evening Breeze", {{{56, 189, 248}, {129, 140, 248}, {253, 186, 116}, {30, 58, 138}}}, 75, 140, 800}};
}  // namespace

const IndoorSceneSpec& IndoorShowsMode::sceneSpec(uint8_t sceneId) {
  const uint8_t idx = (sceneId >= 1 && sceneId <= 10) ? static_cast<uint8_t>(sceneId - 1) : 0;
  return INDOOR_SCENES[idx];
}

void IndoorShowsMode::render(const EffectContext& ctx, FrameBuffer& out) {
  const IndoorSceneSpec& scene = sceneSpec(ctx.subEffectId);
  const float speedFactor = 0.25f + (static_cast<float>(ctx.speed) / 255.0f) * 1.25f;
  const float t = static_cast<float>(ctx.nowMs) * 0.0012f * speedFactor;

  for (uint16_t i = 0; i < ctx.pixelCount; ++i) {
    const float spatial = static_cast<float>(i) * 0.14f;
    const float wave = 0.5f + 0.5f * std::sin(t + spatial);
    const uint8_t pos = static_cast<uint8_t>(wave * 255.0f);
    const float breathe = 0.65f + 0.35f * std::sin((t * 0.6f) + (spatial * 0.5f));
    out[i] = scaleColor(samplePalette(scene.palette, pos), static_cast<uint8_t>(breathe * 210.0f));
  }
}

}  // namespace led_engine
