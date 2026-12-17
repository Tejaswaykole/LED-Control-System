#include "firmware_app.h"
#include "firmware_config.h"
#include "hardware_config.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Arduino.h>
#endif

namespace app {

FirmwareApp::FirmwareApp()
    : initialized_(false),
      brightness_(fw_config::BRIGHTNESS_MAX_CEILING, fw_config::BRIGHTNESS_DEFAULT_TARGET),
      touch_(led_config::TOUCH_ACTIVE_HIGH, fw_config::TOUCH_DEBOUNCE_MS) {}

bool FirmwareApp::begin() {
  const bool ledOk = ledDriver_.begin();
  stateMgr_.begin();
  engine_.begin();
  audio_.begin();
  touch_.begin();
  auth_.begin();
  wifi_.begin(stateMgr_, 0);
  cloud_.begin(stateMgr_);
  server_.begin(stateMgr_, engine_, brightness_, mapping_, wifi_, auth_);
  diagnostics_.printStartupBanner();
  initialized_ = ledOk;
  return initialized_;
}

void FirmwareApp::tick(uint32_t nowMs) {
  if (!initialized_) {
    return;
  }

  // 1. Non-blocking brightness ramp
  if (brightness_.update(nowMs)) {
    ledDriver_.setBrightness(brightness_.current());
  }

  // 2. Non-blocking KY-037 analog sampling (only reads hardware ADC if verified)
  if (audio_.shouldSample(nowMs)) {
    uint16_t rawAdc = 0;
#if defined(ARDUINO) && !defined(UNIT_TEST)
    if (led_config::KY037_VOLTAGE_VERIFIED) {
      rawAdc = static_cast<uint16_t>(analogRead(led_config::PIN_MIC_ANALOG_CANDIDATE));
    }
#endif
    audio_.processSample(rawAdc, nowMs);
  }

  // 3. Non-blocking capacitive touch event -> Mode 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 1
  bool rawTouch = false;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  if (led_config::TOUCH_MODULE_VERIFIED) {
    rawTouch = digitalRead(led_config::PIN_TOUCH_INPUT_CANDIDATE) == HIGH;
  }
#endif
  if (touch_.update(rawTouch, nowMs)) {
    const auto next = engine_.cycleModeByTouch(nowMs);
    stateMgr_.setPower(true, state::InputSource::Touch, nowMs);
    stateMgr_.setMode(static_cast<uint8_t>(next), state::InputSource::Touch, nowMs);
  }

  // 4. Non-blocking 6-mode lighting engine tick
  engine_.tick(nowMs,
               audio_.latest(),
               led_config::KY037_VOLTAGE_VERIFIED,
               mapping_,
               brightness_,
               ledDriver_);

  // 5. Non-blocking Wi-Fi + REST/WebSocket + Cloud MQTT handling
  wifi_.tick(stateMgr_, nowMs);
  server_.tick(nowMs);
  cloud_.tick(nowMs, stateMgr_, engine_, brightness_);

  // 6. Periodic structured serial diagnostics
  if (diagnostics_.shouldLog(nowMs)) {
    diagnostics::DiagnosticSnapshot snap{
        initialized_,
        ledDriver_.isInitialized(),
        ledDriver_.pixelCount(),
        brightness_.current(),
        brightness_.target(),
        activeModeIndex(),
        audio_.latest(),
        touch_.isPressed(),
        led_driver::ValidationPattern::AllOff};
    diagnostics_.logSnapshot(snap, nowMs);
  }
}

}  // namespace app
