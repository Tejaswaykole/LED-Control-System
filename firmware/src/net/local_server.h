#pragma once

#include <cstdint>
#include "config/pixel_mapping.h"
#include "led/brightness_manager.h"
#include "led/engine/LightingEngine.h"
#include "net/local_auth.h"
#include "net/wifi_manager.h"
#include "state/device_state_manager.h"

namespace net {

class LocalServer {
 public:
  LocalServer();

  void begin(state::DeviceStateManager& stateMgr,
             led_engine::LightingEngine& engine,
             led_driver::BrightnessManager& brightness,
             led_mapping::PixelMapping& mapping,
             WiFiManager& wifi,
             LocalAuth& auth);

  void tick(uint32_t nowMs);
  void broadcastStateIfChanged();

 private:
  state::DeviceStateManager* stateMgr_;
  led_engine::LightingEngine* engine_;
  led_driver::BrightnessManager* brightness_;
  led_mapping::PixelMapping* mapping_;
  WiFiManager* wifi_;
  LocalAuth* auth_;
  uint32_t lastBroadcastRevision_;
};

}  // namespace net
