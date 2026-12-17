#pragma once

#include <cstdint>
#include "config/pixel_mapping.h"
#include "diagnostics/serial_diagnostics.h"
#include "input/touch_sensor.h"
#include "led/brightness_manager.h"
#include "led/engine/LightingEngine.h"
#include "led/led_driver.h"
#include "net/local_auth.h"
#include "net/local_server.h"
#include "net/wifi_manager.h"
#include "cloud/cloud_client.h"
#include "sensors/ky037_audio.h"
#include "state/device_state_manager.h"

namespace app {

class FirmwareApp {
 public:
  FirmwareApp();

  bool begin();
  void tick(uint32_t nowMs);

  uint8_t activeModeIndex() const {
    return static_cast<uint8_t>(engine_.modeManager().currentMode());
  }
  const led_mapping::PixelMapping& mapping() const { return mapping_; }
  const led_driver::SafeLedDriver& ledDriver() const { return ledDriver_; }
  const led_driver::BrightnessManager& brightness() const { return brightness_; }
  led_engine::LightingEngine& engine() { return engine_; }
  state::DeviceStateManager& stateManager() { return stateMgr_; }

 private:
  bool initialized_;
  led_mapping::PixelMapping mapping_;
  led_driver::SafeLedDriver ledDriver_;
  led_driver::BrightnessManager brightness_;
  led_engine::LightingEngine engine_;
  state::DeviceStateManager stateMgr_;
  net::LocalAuth auth_;
  net::WiFiManager wifi_;
  net::LocalServer server_;
  cloud::CloudClient cloud_;
  sensors::Ky037Audio audio_;
  input::TouchSensor touch_;
  diagnostics::SerialDiagnostics diagnostics_;
};

}  // namespace app
