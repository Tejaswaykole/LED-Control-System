#include "ModeManager.h"

namespace led_engine {

ModeManager::ModeManager()
    : currentMode_(PrimaryMode::RGB_EFFECTS), subEffects_{1, 1, 1, 1, 1, 1} {}

bool ModeManager::isValidMode(uint8_t rawMode) {
  return rawMode >= 1 && rawMode <= 6;
}

uint8_t ModeManager::maxSubEffects(PrimaryMode mode) {
  switch (mode) {
    case PrimaryMode::RGB_EFFECTS:
      return 8;
    case PrimaryMode::INDOOR_SHOWS:
      return 10;
    case PrimaryMode::GAME_ANIMATIONS:
      return 10;
    case PrimaryMode::TWINKLE_STARS:
      return 4;
    case PrimaryMode::AMBIENT_THEMES:
      return 30;
    case PrimaryMode::MUSIC_REACTIVE:
      return 4;
  }
  return 1;
}

const char* ModeManager::modeName(PrimaryMode mode) {
  switch (mode) {
    case PrimaryMode::RGB_EFFECTS:
      return "RGB_EFFECTS";
    case PrimaryMode::INDOOR_SHOWS:
      return "INDOOR_SHOWS";
    case PrimaryMode::GAME_ANIMATIONS:
      return "GAME_ANIMATIONS";
    case PrimaryMode::TWINKLE_STARS:
      return "TWINKLE_STARS";
    case PrimaryMode::AMBIENT_THEMES:
      return "AMBIENT_THEMES";
    case PrimaryMode::MUSIC_REACTIVE:
      return "MUSIC_REACTIVE";
  }
  return "UNKNOWN";
}

uint8_t ModeManager::currentSubEffect(PrimaryMode mode) const {
  const uint8_t idx = static_cast<uint8_t>(mode) - 1;
  return subEffects_[idx];
}

bool ModeManager::setMode(PrimaryMode mode) {
  if (!isValidMode(static_cast<uint8_t>(mode))) {
    return false;
  }
  currentMode_ = mode;
  return true;
}

PrimaryMode ModeManager::cycleNextMode() {
  const uint8_t next = static_cast<uint8_t>((static_cast<uint8_t>(currentMode_) % 6) + 1);
  currentMode_ = static_cast<PrimaryMode>(next);
  return currentMode_;
}

bool ModeManager::setSubEffect(PrimaryMode mode, uint8_t subEffectId) {
  if (!isValidMode(static_cast<uint8_t>(mode))) {
    return false;
  }
  const uint8_t maxId = maxSubEffects(mode);
  const uint8_t clamped = subEffectId < 1 ? 1 : (subEffectId > maxId ? maxId : subEffectId);
  subEffects_[static_cast<uint8_t>(mode) - 1] = clamped;
  return true;
}

}  // namespace led_engine
