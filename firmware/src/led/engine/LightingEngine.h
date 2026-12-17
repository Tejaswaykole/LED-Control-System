#pragma once

#include <cstdint>
#include "config/pixel_mapping.h"
#include "led/brightness_manager.h"
#include "led/effects/ambient/ambient_themes.h"
#include "led/effects/games/game_animations.h"
#include "led/effects/indoor/indoor_shows.h"
#include "led/effects/music/music_reactive.h"
#include "led/effects/rgb/rgb_effects.h"
#include "led/effects/twinkle/twinkle_stars.h"
#include "led/engine/IEffect.h"
#include "led/engine/ModeManager.h"
#include "led/engine/TransitionManager.h"
#include "led/led_driver.h"
#include "sensors/ky037_audio.h"

namespace led_engine {

struct EngineConfig {
  bool power;
  uint8_t speed;
  RgbColor primaryColor;
  Palette4 palette;
  bool musicAutoCycle;
  uint16_t musicCycleIntervalSec;
  uint8_t musicSensitivity;
  uint16_t musicNoiseThreshold;
  uint16_t transitionDurationMs;
};

class LightingEngine {
 public:
  LightingEngine();

  void begin();
  void setPower(bool power, uint32_t nowMs);
  bool power() const { return config_.power; }

  void setSpeed(uint8_t speed);
  void setPrimaryColor(RgbColor color);
  void setPalette(const Palette4& palette);
  void setMusicConfig(bool autoCycle, uint16_t intervalSec, uint8_t sensitivity, uint16_t threshold);

  bool selectMode(PrimaryMode mode, uint32_t nowMs);
  PrimaryMode cycleModeByTouch(uint32_t nowMs);
  bool selectSubEffect(uint8_t subEffectId, uint32_t nowMs);

  void tick(uint32_t nowMs,
            const sensors::AudioTelemetry& audio,
            bool audioValid,
            const led_mapping::PixelMapping& mapping,
            led_driver::BrightnessManager& brightness,
            led_driver::SafeLedDriver& driver);

  const ModeManager& modeManager() const { return modeManager_; }
  const TransitionManager& transitions() const { return transition_; }
  const FrameBuffer& outputBuffer() const { return outputBuffer_; }
  const EngineConfig& config() const { return config_; }

 private:
  IEffect* activeEffect();

  ModeManager modeManager_;
  TransitionManager transition_;
  EngineConfig config_;

  RgbEffectsMode rgbMode_;
  IndoorShowsMode indoorMode_;
  GameAnimationsMode gameMode_;
  TwinkleStarsMode twinkleMode_;
  AmbientThemesMode ambientMode_;
  MusicReactiveMode musicMode_;

  FrameBuffer targetBuffer_;
  FrameBuffer outputBuffer_;
  uint32_t lastFrameMs_;
};

}  // namespace led_engine
