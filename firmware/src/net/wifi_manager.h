#pragma once

#include <cstdint>
#include "state/device_state_manager.h"

namespace net {

class WiFiManager {
 public:
  WiFiManager();

  void begin(state::DeviceStateManager& stateMgr, uint32_t nowMs);
  void tick(state::DeviceStateManager& stateMgr, uint32_t nowMs);

  bool saveCredentials(const char* ssid, const char* password);
  void resetCredentials(state::DeviceStateManager& stateMgr, uint32_t nowMs);
  bool hasCredentials() const { return hasCreds_; }

  state::NetworkMode mode() const { return mode_; }
  const char* apSsid() const { return apSsid_; }

 private:
  void startStationConnect(uint32_t nowMs);
  void startApFallback(state::DeviceStateManager& stateMgr, uint32_t nowMs);

  bool hasCreds_;
  char ssid_[33];
  char password_[65];
  char apSsid_[32];
  char apPassword_[32];

  state::NetworkMode mode_;
  uint32_t stateEnteredMs_;
  uint8_t connectAttempts_;
  uint32_t lastReconnectCheckMs_;
  bool mdnsStarted_;
};

}  // namespace net
