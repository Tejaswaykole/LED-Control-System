#pragma once

#include <cstdint>
#include "led/brightness_manager.h"
#include "led/engine/LightingEngine.h"
#include "state/device_state_manager.h"

namespace cloud {

enum class CloudStatus : uint8_t {
  Unpaired = 0,
  Offline = 1,
  Connecting = 2,
  Connected = 3
};

class CloudClient {
 public:
  CloudClient();

  void begin(state::DeviceStateManager& stateMgr);
  void tick(uint32_t nowMs,
            state::DeviceStateManager& stateMgr,
            led_engine::LightingEngine& engine,
            led_driver::BrightnessManager& brightness);

  bool saveProvisioning(const char* brokerHost,
                        uint16_t port,
                        const char* deviceId,
                        const char* deviceToken,
                        const char* rootCaPem);
  void clearProvisioning();
  bool isPaired() const { return paired_; }
  CloudStatus status() const { return status_; }

  bool formatTopic(const char* channel, char* outBuf, size_t outSize) const;
  bool isDuplicateCommand(const char* commandId);
  bool applyRemoteCommand(const char* commandId,
                          const char* commandType,
                          int32_t intValue,
                          bool boolValue,
                          uint32_t nowMs,
                          state::DeviceStateManager& stateMgr,
                          led_engine::LightingEngine& engine,
                          led_driver::BrightnessManager& brightness);

 private:
  bool paired_;
  CloudStatus status_;
  char brokerHost_[64];
  uint16_t brokerPort_;
  char deviceId_[32];
  char deviceToken_[96];
  uint32_t lastReconnectAttemptMs_;
  uint32_t lastReportedRevision_;
  char lastCommandIds_[4][64];
  uint8_t nextCmdSlot_;
};

}  // namespace cloud
