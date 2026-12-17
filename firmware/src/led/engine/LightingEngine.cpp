#include "LightingEngine.h"

namespace led_engine {

namespace {
constexpr uint32_t FRAME_INTERVAL_MS = 16;  // ~60 FPS non-blocking frame tick
}

LightingEngine::LightingEngine()
    : config_{true,
              140,
              {56, 189, 248},
              {{{56, 189, 248}, {129, 140, 248}, {52, 211, 153}, {244, 114, 182}}},
              true,
              30,
              165,
              45,
              450},
      targetBuffer_{},
      outputBuffer_{},
      lastFrameMs_(0) {}

void LightingEngine::begin() {
  rgbMode_.reset();
  indoorMode_.reset();
  gameMode_.reset();
  twinkleMode_.reset();
  ambientMode_.reset();
  musicMode_.reset();
  targetBuffer_.fill({0, 0, 0});
  outputBuffer_.fill({0, 0, 0});
  transition_.cancel();
}

void LightingEngine::setPower(bool power, uint32_t nowMs) {
  if (config_.power == power) {
    return;
  }
  config_.power = power;
  transition_.startTransition(outputBuffer_, nowMs, config_.transitionDurationMs);
}

void LightingEngine::setSpeed(uint8_t speed) {
  config_.speed = speed;
}

void LightingEngine::setPrimaryColor(RgbColor color) {
  config_.primaryColor = color;
}

void LightingEngine::setPalette(const Palette4& palette) {
  config_.palette = palette;
}

void LightingEngine::setMusicConfig(bool autoCycle,
                                    uint16_t intervalSec,
                                    uint8_t sensitivity,
                                    uint16_t threshold) {
  config_.musicAutoCycle = autoCycle;
  config_.musicCycleIntervalSec = intervalSec < 5 ? 5 : intervalSec;
  config_.musicSensitivity = sensitivity;
  config_.musicNoiseThreshold = threshold;
}

bool LightingEngine::selectMode(PrimaryMode mode, uint32_t nowMs) {
  if (!ModeManager::isValidMode(static_cast<uint8_t>(mode))) {
    return false;
  }
  if (modeManager_.currentMode() != mode) {
    transition_.startTransition(outputBuffer_, nowMs, config_.transitionDurationMs);
    modeManager_.setMode(mode);
    activeEffect()->reset();
  }
  return true;
}

PrimaryMode LightingEngine::cycleModeByTouch(uint32_t nowMs) {
  transition_.startTransition(outputBuffer_, nowMs, config_.transitionDurationMs);
  config_.power = true;
  const PrimaryMode next = modeManager_.cycleNextMode();
  activeEffect()->reset();
  return next;
}

bool LightingEngine::selectSubEffect(uint8_t subEffectId, uint32_t nowMs) {
  const PrimaryMode mode = modeManager_.currentMode();
  if (modeManager_.currentSubEffect(mode) != subEffectId) {
    transition_.startTransition(outputBuffer_, nowMs, config_.transitionDurationMs);
    modeManager_.setSubEffect(mode, subEffectId);
  }
  return true;
}

IEffect* LightingEngine::activeEffect() {
  switch (modeManager_.currentMode()) {
    case PrimaryMode::RGB_EFFECTS:
      return &rgbMode_;
    case PrimaryMode::INDOOR_SHOWS:
      return &indoorMode_;
    case PrimaryMode::GAME_ANIMATIONS:
      return &gameMode_;
    case PrimaryMode::TWINKLE_STARS:
      return &twinkleMode_;
    case PrimaryMode::AMBIENT_THEMES:
      return &ambientMode_;
    case PrimaryMode::MUSIC_REACTIVE:
      return &musicMode_;
  }
  return &rgbMode_;
}

void LightingEngine::tick(uint32_t nowMs,
                          const sensors::AudioTelemetry& audio,
                          bool audioValid,
                          const led_mapping::PixelMapping& mapping,
                          led_driver::BrightnessManager& brightness,
                          led_driver::SafeLedDriver& driver) {
  if (nowMs - lastFrameMs_ < FRAME_INTERVAL_MS) {
    return;
  }
  const uint32_t dtMs = nowMs - lastFrameMs_;
  lastFrameMs_ = nowMs;

  if (!config_.power) {
    targetBuffer_.fill({0, 0, 0});
  } else {
    EffectContext ctx{
        nowMs,
        dtMs,
        driver.pixelCount(),
        config_.speed,
        modeManager_.currentSubEffect(),
        config_.primaryColor,
        config_.palette,
        audio,
        audioValid,
        config_.musicAutoCycle,
        config_.musicCycleIntervalSec,
        config_.musicSensitivity,
        config_.musicNoiseThreshold};
    activeEffect()->render(ctx, targetBuffer_);
  }

  transition_.blend(targetBuffer_, nowMs, outputBuffer_);

  const uint8_t brightScale = brightness.current();
  for (uint16_t logical = 0; logical < driver.pixelCount(); ++logical) {
    const int32_t physical = mapping.toPhysicalIndex(logical);
    if (physical >= 0) {
      const RgbColor scaled = scaleColor(outputBuffer_[logical], brightScale);
      driver.setPixel(physical, scaled.r, scaled.g, scaled.b);
    }
  }
  driver.show();
}

}  // namespace led_engine
