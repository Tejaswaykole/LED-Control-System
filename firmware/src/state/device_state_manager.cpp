#include "device_state_manager.h"
#include <cstring>
#include "firmware_config.h"
#include "led/engine/ModeManager.h"

namespace state {

DeviceStateManager::DeviceStateManager() : snapshot_{} {
  std::strncpy(snapshot_.deviceId, "esp32-led-92px", sizeof(snapshot_.deviceId) - 1);
  std::strncpy(snapshot_.firmwareVersion,
               fw_config::FIRMWARE_VERSION,
               sizeof(snapshot_.firmwareVersion) - 1);
  snapshot_.power = true;
  snapshot_.brightness = fw_config::BRIGHTNESS_DEFAULT_TARGET;
  snapshot_.mode = 1;
  snapshot_.subEffectId = 1;
  snapshot_.color = {56, 189, 248};
  snapshot_.speed = 140;
  snapshot_.musicAutoCycle = true;
  snapshot_.musicCycleIntervalSec = 30;
  snapshot_.musicSensitivity = fw_config::MIC_SENSITIVITY_DEFAULT;
  snapshot_.musicNoiseThreshold = fw_config::MIC_NOISE_THRESHOLD_DEFAULT;
  snapshot_.calibration = led_mapping::PixelMapping::defaultUnverifiedProfile();
  snapshot_.networkMode = NetworkMode::Offline;
  snapshot_.wifiConnected = false;
  snapshot_.provisioningActive = false;
  std::strncpy(snapshot_.ipAddress, "0.0.0.0", sizeof(snapshot_.ipAddress) - 1);
  std::strncpy(snapshot_.mdnsHost, "led-control.local", sizeof(snapshot_.mdnsHost) - 1);
  snapshot_.lastInputSource = InputSource::System;
  snapshot_.revision = 1;
  snapshot_.updatedAtMs = 0;
}

void DeviceStateManager::begin() {
  snapshot_.revision = 1;
}

void DeviceStateManager::bumpRevision(InputSource source, uint32_t nowMs) {
  snapshot_.lastInputSource = source;
  snapshot_.updatedAtMs = nowMs;
  ++snapshot_.revision;
}

bool DeviceStateManager::setPower(bool power, InputSource source, uint32_t nowMs) {
  if (snapshot_.power == power) return false;
  snapshot_.power = power;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setBrightness(uint8_t brightness, InputSource source, uint32_t nowMs) {
  const uint8_t clamped =
      brightness > fw_config::BRIGHTNESS_MAX_CEILING ? fw_config::BRIGHTNESS_MAX_CEILING : brightness;
  if (snapshot_.brightness == clamped) return false;
  snapshot_.brightness = clamped;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setMode(uint8_t mode, InputSource source, uint32_t nowMs) {
  if (!led_engine::ModeManager::isValidMode(mode)) return false;
  if (snapshot_.mode == mode) return false;
  snapshot_.mode = mode;
  snapshot_.subEffectId = 1;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setSubEffect(uint8_t subEffectId, InputSource source, uint32_t nowMs) {
  const auto modeEnum = static_cast<led_engine::PrimaryMode>(snapshot_.mode);
  const uint8_t maxId = led_engine::ModeManager::maxSubEffects(modeEnum);
  if (subEffectId < 1 || subEffectId > maxId) return false;
  if (snapshot_.subEffectId == subEffectId) return false;
  snapshot_.subEffectId = subEffectId;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setColor(led_engine::RgbColor color, InputSource source, uint32_t nowMs) {
  snapshot_.color = color;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setSpeed(uint8_t speed, InputSource source, uint32_t nowMs) {
  if (snapshot_.speed == speed) return false;
  snapshot_.speed = speed;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setMusicConfig(bool autoCycle,
                                        uint16_t intervalSec,
                                        uint8_t sensitivity,
                                        uint16_t threshold,
                                        InputSource source,
                                        uint32_t nowMs) {
  const uint16_t clampedInterval = intervalSec < 5 ? 5 : (intervalSec > 300 ? 300 : intervalSec);
  snapshot_.musicAutoCycle = autoCycle;
  snapshot_.musicCycleIntervalSec = clampedInterval;
  snapshot_.musicSensitivity = sensitivity;
  snapshot_.musicNoiseThreshold = threshold;
  bumpRevision(source, nowMs);
  return true;
}

bool DeviceStateManager::setCalibration(const led_mapping::CalibrationProfile& cal,
                                        InputSource source,
                                        uint32_t nowMs) {
  snapshot_.calibration = cal;
  bumpRevision(source, nowMs);
  return true;
}

void DeviceStateManager::setNetworkState(NetworkMode mode,
                                         bool wifiConnected,
                                         bool provisioningActive,
                                         const char* ip,
                                         uint32_t nowMs) {
  snapshot_.networkMode = mode;
  snapshot_.wifiConnected = wifiConnected;
  snapshot_.provisioningActive = provisioningActive;
  if (ip != nullptr) {
    std::strncpy(snapshot_.ipAddress, ip, sizeof(snapshot_.ipAddress) - 1);
    snapshot_.ipAddress[sizeof(snapshot_.ipAddress) - 1] = '\0';
  }
  bumpRevision(InputSource::System, nowMs);
}

const char* DeviceStateManager::inputSourceName(InputSource source) {
  switch (source) {
    case InputSource::Mobile:
      return "mobile";
    case InputSource::Web:
      return "web";
    case InputSource::Touch:
      return "touch";
    default:
      return "system";
  }
}

const char* DeviceStateManager::networkModeName(NetworkMode mode) {
  switch (mode) {
    case NetworkMode::StationConnecting:
      return "connecting";
    case NetworkMode::StationConnected:
      return "station";
    case NetworkMode::ApFallback:
      return "ap_fallback";
    default:
      return "offline";
  }
}

}  // namespace state
