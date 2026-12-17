#pragma once

#include <cstdint>
#include "config/pixel_mapping.h"
#include "led/engine/LightingEngine.h"

namespace state {

enum class NetworkMode : uint8_t {
  Offline = 0,
  StationConnecting = 1,
  StationConnected = 2,
  ApFallback = 3
};

enum class InputSource : uint8_t {
  System = 0,
  Mobile = 1,
  Web = 2,
  Touch = 3
};

struct DeviceSnapshot {
  char deviceId[32];
  char firmwareVersion[24];
  bool power;
  uint8_t brightness;
  uint8_t mode;         // 1..6
  uint8_t subEffectId;  // 1..30 depending on mode
  led_engine::RgbColor color;
  uint8_t speed;
  bool musicAutoCycle;
  uint16_t musicCycleIntervalSec;
  uint8_t musicSensitivity;
  uint16_t musicNoiseThreshold;
  led_mapping::CalibrationProfile calibration;
  NetworkMode networkMode;
  bool wifiConnected;
  bool provisioningActive;
  char ipAddress[20];
  char mdnsHost[32];
  InputSource lastInputSource;
  uint32_t revision;
  uint32_t updatedAtMs;
};

class DeviceStateManager {
 public:
  DeviceStateManager();

  void begin();
  const DeviceSnapshot& snapshot() const { return snapshot_; }

  bool setPower(bool power, InputSource source, uint32_t nowMs);
  bool setBrightness(uint8_t brightness, InputSource source, uint32_t nowMs);
  bool setMode(uint8_t mode, InputSource source, uint32_t nowMs);
  bool setSubEffect(uint8_t subEffectId, InputSource source, uint32_t nowMs);
  bool setColor(led_engine::RgbColor color, InputSource source, uint32_t nowMs);
  bool setSpeed(uint8_t speed, InputSource source, uint32_t nowMs);
  bool setMusicConfig(bool autoCycle,
                      uint16_t intervalSec,
                      uint8_t sensitivity,
                      uint16_t threshold,
                      InputSource source,
                      uint32_t nowMs);
  bool setCalibration(const led_mapping::CalibrationProfile& cal, InputSource source, uint32_t nowMs);

  void setNetworkState(NetworkMode mode,
                       bool wifiConnected,
                       bool provisioningActive,
                       const char* ip,
                       uint32_t nowMs);

  static const char* inputSourceName(InputSource source);
  static const char* networkModeName(NetworkMode mode);

 private:
  void bumpRevision(InputSource source, uint32_t nowMs);
  DeviceSnapshot snapshot_;
};

}  // namespace state
