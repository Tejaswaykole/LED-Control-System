#pragma once

#include <cstdint>

namespace led_engine {

enum class PrimaryMode : uint8_t {
  RGB_EFFECTS = 1,
  INDOOR_SHOWS = 2,
  GAME_ANIMATIONS = 3,
  TWINKLE_STARS = 4,
  AMBIENT_THEMES = 5,
  MUSIC_REACTIVE = 6
};

class ModeManager {
 public:
  ModeManager();

  PrimaryMode currentMode() const { return currentMode_; }
  uint8_t currentSubEffect(PrimaryMode mode) const;
  uint8_t currentSubEffect() const { return currentSubEffect(currentMode_); }

  bool setMode(PrimaryMode mode);
  PrimaryMode cycleNextMode();
  bool setSubEffect(PrimaryMode mode, uint8_t subEffectId);

  static bool isValidMode(uint8_t rawMode);
  static uint8_t maxSubEffects(PrimaryMode mode);
  static const char* modeName(PrimaryMode mode);

 private:
  PrimaryMode currentMode_;
  uint8_t subEffects_[6];
};

}  // namespace led_engine
