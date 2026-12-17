#include "game_animations.h"
#include <cmath>

namespace led_engine {

namespace {
constexpr const char* GAME_ANIMATION_NAMES[10] = {
    "Snake-Inspired Movement",
    "Pac-Man-Inspired Chase",
    "Pong-Inspired Movement",
    "Bouncing Ball",
    "Breakout-Inspired Animation",
    "Maze Runner",
    "Reaction-Inspired Animation",
    "Memory Colors",
    "Catch the Dot",
    "Light Racer"};
}  // namespace

GameAnimationsMode::GameAnimationsMode()
    : autoCycle_(true), cycleIntervalMs_(18000), cycleStartMs_(0) {}

void GameAnimationsMode::reset() {
  cycleStartMs_ = 0;
}

void GameAnimationsMode::setAutoCycle(bool enabled, uint32_t intervalMs) {
  autoCycle_ = enabled;
  cycleIntervalMs_ = intervalMs < 15000 ? 15000 : (intervalMs > 20000 ? 20000 : intervalMs);
}

const char* GameAnimationsMode::animationName(uint8_t animId) {
  if (animId < 1 || animId > 10) return "Unknown";
  return GAME_ANIMATION_NAMES[animId - 1];
}

uint8_t GameAnimationsMode::activeAnimationId(uint32_t nowMs, uint8_t requestedId) const {
  if (!autoCycle_) {
    return (requestedId >= 1 && requestedId <= 10) ? requestedId : 1;
  }
  const uint32_t elapsed = nowMs - cycleStartMs_;
  return static_cast<uint8_t>(((elapsed / cycleIntervalMs_) % 10) + 1);
}

void GameAnimationsMode::render(const EffectContext& ctx, FrameBuffer& out) {
  const uint16_t N = ctx.pixelCount;
  const uint8_t animId = activeAnimationId(ctx.nowMs, ctx.subEffectId);
  const uint32_t step = (ctx.nowMs * (1 + ctx.speed / 24)) / 45;

  for (uint16_t i = 0; i < N; ++i) {
    out[i] = {2, 4, 8};  // Subtle dark perimeter backdrop
  }

  switch (animId) {
    case 1: {  // Snake-inspired movement (6-pixel snake + food dot)
      const uint16_t head = static_cast<uint16_t>(step % N);
      const uint16_t food = static_cast<uint16_t>((head + 29) % N);
      out[food] = {220, 60, 40};
      for (uint16_t s = 0; s < 6; ++s) {
        const uint16_t idx = static_cast<uint16_t>((head + N - s) % N);
        out[idx] = scaleColor({40, 220, 90}, static_cast<uint8_t>(230 - s * 30));
      }
      break;
    }
    case 2: {  // Pac-Man-inspired chase (yellow chaser + 2 ghosts)
      const uint16_t pac = static_cast<uint16_t>(step % N);
      const uint16_t ghost1 = static_cast<uint16_t>((pac + N - 7) % N);
      const uint16_t ghost2 = static_cast<uint16_t>((pac + N - 13) % N);
      out[pac] = {245, 200, 20};
      out[(pac + 1) % N] = {245, 200, 20};
      out[ghost1] = {230, 50, 70};
      out[ghost2] = {56, 189, 248};
      break;
    }
    case 3: {  // Pong-inspired movement (back-and-forth ball between two paddles)
      const uint16_t span = N / 2;
      const uint16_t cycle = static_cast<uint16_t>(step % (span * 2));
      const uint16_t ball = cycle < span ? cycle : static_cast<uint16_t>(span * 2 - cycle);
      out[0] = {56, 189, 248};
      out[1] = {56, 189, 248};
      out[span] = {249, 115, 22};
      out[span - 1] = {249, 115, 22};
      out[ball] = {220, 240, 255};
      break;
    }
    case 4: {  // Bouncing ball (gravity-like easing on half-perimeter)
      const float phase = std::fmod(static_cast<float>(step) * 0.05f, 3.14159f);
      const uint16_t pos = static_cast<uint16_t>(std::sin(phase) * static_cast<float>(N - 1));
      out[pos] = {56, 189, 248};
      out[(pos + 1) % N] = {24, 90, 140};
      break;
    }
    case 5: {  // Breakout-inspired (brick cluster + bouncing ball)
      for (uint16_t b = 0; b < 12; ++b) {
        out[b] = (b % 2 == 0) ? RgbColor{239, 68, 68} : RgbColor{245, 158, 11};
      }
      const uint16_t ball = static_cast<uint16_t>(12 + (step % (N - 12)));
      out[ball] = {200, 230, 255};
      break;
    }
    case 6: {  // Maze runner (explorer + corner markers)
      for (uint8_t c = 0; c < 4; ++c) {
        out[(c * (N / 4)) % N] = {30, 60, 110};
      }
      const uint16_t runner = static_cast<uint16_t>(step % N);
      out[runner] = {52, 211, 153};
      out[(runner + N - 1) % N] = {16, 120, 80};
      break;
    }
    case 7: {  // Reaction-inspired (expanding target ring around perimeter)
      const uint16_t center = N / 2;
      const uint16_t radius = static_cast<uint16_t>(step % (N / 4));
      out[(center + radius) % N] = {244, 63, 94};
      out[(center + N - radius) % N] = {244, 63, 94};
      break;
    }
    case 8: {  // Memory colors (4 quadrant blocks pulsing in sequence)
      const uint8_t activeQuad = static_cast<uint8_t>((step / 16) % 4);
      const RgbColor quadColors[4] = {{239, 68, 68}, {34, 197, 94}, {59, 130, 246}, {234, 179, 8}};
      const uint16_t qLen = N / 4;
      for (uint16_t i = 0; i < qLen; ++i) {
        out[(activeQuad * qLen + i) % N] = scaleColor(quadColors[activeQuad], 180);
      }
      break;
    }
    case 9: {  // Catch the dot (target dot + fast catcher)
      const uint16_t target = static_cast<uint16_t>((step / 24 * 17) % N);
      const uint16_t catcher = static_cast<uint16_t>((step * 2) % N);
      out[target] = {250, 204, 21};
      out[catcher] = {56, 189, 248};
      break;
    }
    default: {  // 10: Light racer (dual opposing racers with trails)
      const uint16_t r1 = static_cast<uint16_t>(step % N);
      const uint16_t r2 = static_cast<uint16_t>((N - 1) - (step % N));
      for (uint16_t t = 0; t < 5; ++t) {
        out[(r1 + N - t) % N] = scaleColor({56, 189, 248}, static_cast<uint8_t>(220 - t * 40));
        out[(r2 + t) % N] = scaleColor({236, 72, 153}, static_cast<uint8_t>(220 - t * 40));
      }
      break;
    }
  }
}

}  // namespace led_engine
