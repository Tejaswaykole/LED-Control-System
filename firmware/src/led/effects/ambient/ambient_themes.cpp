#include "ambient_themes.h"
#include <cmath>

namespace led_engine {

namespace {
constexpr AmbientThemeSpec AMBIENT_THEMES[30] = {
    {1, "Nordic Dawn", {{{56, 189, 248}, {125, 211, 252}, {253, 230, 138}, {30, 58, 138}}}, 900, 150},
    {2, "Kyoto Lantern", {{{249, 115, 22}, {251, 146, 60}, {254, 240, 138}, {154, 52, 18}}}, 850, 145},
    {3, "Deep Ocean", {{{2, 132, 199}, {14, 116, 144}, {15, 23, 42}, {56, 189, 248}}}, 950, 140},
    {4, "Moss & Mist", {{{16, 185, 129}, {52, 211, 153}, {6, 78, 59}, {167, 243, 208}}}, 900, 135},
    {5, "Sunset Ember", {{{251, 113, 133}, {245, 158, 11}, {190, 18, 60}, {253, 186, 116}}}, 850, 150},
    {6, "Midnight Indigo", {{{79, 70, 229}, {67, 56, 202}, {30, 27, 75}, {129, 140, 248}}}, 950, 130},
    {7, "Warm Tungsten", {{{251, 191, 36}, {245, 158, 11}, {120, 53, 15}, {254, 243, 199}}}, 800, 140},
    {8, "Arctic Aurora", {{{45, 212, 191}, {99, 102, 241}, {16, 185, 129}, {30, 41, 59}}}, 900, 150},
    {9, "Rose Quartz", {{{244, 114, 182}, {251, 207, 232}, {219, 39, 119}, {253, 242, 248}}}, 850, 135},
    {10, "Espresso Velvet", {{{180, 83, 9}, {146, 64, 14}, {69, 26, 3}, {217, 119, 6}}}, 900, 125},
    {11, "Cyber Mint", {{{52, 211, 153}, {6, 182, 212}, {16, 185, 129}, {15, 118, 110}}}, 800, 150},
    {12, "Lavender Dusk", {{{192, 132, 252}, {168, 85, 247}, {76, 29, 149}, {233, 213, 255}}}, 900, 140},
    {13, "Copper Canyon", {{{234, 88, 12}, {194, 65, 12}, {154, 52, 18}, {251, 146, 60}}}, 850, 140},
    {14, "Moonlit Slate", {{{148, 163, 184}, {100, 116, 139}, {30, 41, 59}, {203, 213, 225}}}, 950, 120},
    {15, "Matcha Zen", {{{132, 204, 22}, {101, 163, 13}, {63, 98, 18}, {217, 249, 157}}}, 900, 135},
    {16, "Sakura Breeze", {{{253, 164, 175}, {244, 63, 94}, {255, 228, 230}, {190, 18, 60}}}, 850, 140},
    {17, "Volcanic Glow", {{{239, 68, 68}, {220, 38, 38}, {127, 29, 29}, {249, 115, 22}}}, 800, 145},
    {18, "Glacier Ice", {{{186, 230, 253}, {56, 189, 248}, {3, 105, 161}, {224, 242, 254}}}, 900, 140},
    {19, "Golden Hour", {{{250, 204, 21}, {234, 88, 12}, {253, 224, 71}, {180, 83, 9}}}, 850, 155},
    {20, "Cobalt Studio", {{{37, 99, 235}, {59, 130, 246}, {30, 58, 138}, {96, 165, 250}}}, 900, 145},
    {21, "Sage Whisper", {{{110, 231, 183}, {52, 211, 153}, {4, 120, 87}, {209, 250, 229}}}, 900, 130},
    {22, "Plum Nocturne", {{{162, 28, 175}, {134, 25, 143}, {59, 7, 100}, {217, 70, 239}}}, 950, 135},
    {23, "Sandstone Calm", {{{253, 230, 138}, {217, 119, 6}, {180, 83, 9}, {254, 243, 199}}}, 900, 135},
    {24, "Electric Teal", {{{20, 184, 166}, {13, 148, 136}, {15, 118, 110}, {94, 234, 212}}}, 800, 150},
    {25, "Crimson Velvet", {{{190, 18, 60}, {159, 18, 57}, {76, 5, 25}, {244, 63, 94}}}, 900, 135},
    {26, "Starlight Ivory", {{{254, 249, 195}, {253, 224, 71}, {161, 98, 7}, {255, 251, 235}}}, 900, 130},
    {27, "Pacific Fog", {{{103, 232, 249}, {34, 211, 238}, {22, 78, 99}, {207, 250, 254}}}, 950, 130},
    {28, "Orchid Bloom", {{{232, 121, 249}, {192, 38, 211}, {134, 25, 143}, {245, 208, 254}}}, 850, 145},
    {29, "Forest Canopy", {{{34, 197, 94}, {22, 163, 74}, {20, 83, 45}, {134, 239, 172}}}, 900, 140},
    {30, "Obsidian Halo", {{{96, 165, 250}, {59, 130, 246}, {9, 9, 11}, {30, 58, 138}}}, 1000, 125}};
}  // namespace

AmbientThemesMode::AmbientThemesMode()
    : autoCycle_(false), cycleIntervalMs_(18000), cycleStartMs_(0) {}

void AmbientThemesMode::reset() {
  cycleStartMs_ = 0;
}

void AmbientThemesMode::setAutoCycle(bool enabled, uint32_t intervalMs) {
  autoCycle_ = enabled;
  cycleIntervalMs_ = intervalMs < 15000 ? 15000 : (intervalMs > 20000 ? 20000 : intervalMs);
}

const AmbientThemeSpec& AmbientThemesMode::themeSpec(uint8_t themeId) {
  const uint8_t idx = (themeId >= 1 && themeId <= 30) ? static_cast<uint8_t>(themeId - 1) : 0;
  return AMBIENT_THEMES[idx];
}

uint8_t AmbientThemesMode::activeThemeId(uint32_t nowMs, uint8_t requestedId) const {
  if (!autoCycle_) {
    return (requestedId >= 1 && requestedId <= 30) ? requestedId : 1;
  }
  const uint32_t elapsed = nowMs - cycleStartMs_;
  return static_cast<uint8_t>(((elapsed / cycleIntervalMs_) % 30) + 1);
}

void AmbientThemesMode::render(const EffectContext& ctx, FrameBuffer& out) {
  const uint8_t themeId = activeThemeId(ctx.nowMs, ctx.subEffectId);
  const AmbientThemeSpec& theme = themeSpec(themeId);
  const float speedFactor = 0.15f + (static_cast<float>(ctx.speed) / 255.0f) * 0.6f;
  const float t = static_cast<float>(ctx.nowMs) * 0.0008f * speedFactor;

  for (uint16_t i = 0; i < ctx.pixelCount; ++i) {
    const float blend = 0.5f + 0.5f * std::sin(t + (static_cast<float>(i) * 0.09f));
    const uint8_t pos = static_cast<uint8_t>(blend * 255.0f);
    out[i] = scaleColor(samplePalette(theme.palette, pos), theme.preferredBrightness);
  }
}

}  // namespace led_engine
