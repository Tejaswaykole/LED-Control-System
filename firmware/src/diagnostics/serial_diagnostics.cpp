#include "serial_diagnostics.h"
#include "firmware_config.h"
#include "hardware_config.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Arduino.h>
#endif

namespace diagnostics {

SerialDiagnostics::SerialDiagnostics() : lastLogMs_(0) {}

void SerialDiagnostics::printStartupBanner() const {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Serial.println();
  Serial.println("============================================================");
  Serial.print("LED Control System | Firmware v");
  Serial.println(fw_config::FIRMWARE_VERSION);
  Serial.print("Target Board: ");
  Serial.println(fw_config::TARGET_BOARD_NAME);
  Serial.print("Configured Pixels: ");
  Serial.print(led_config::LED_PIXEL_COUNT);
  Serial.print(" (Start Ref: LED ");
  Serial.print(led_config::LED_START_REFERENCE_INDEX);
  Serial.println(")");
  Serial.print("Candidate Pins -> LED_DATA: GPIO");
  Serial.print(led_config::PIN_LED_DATA_CANDIDATE);
  Serial.print(" | MIC_AO: GPIO");
  Serial.print(led_config::PIN_MIC_ANALOG_CANDIDATE);
  Serial.print(" | MIC_DO: GPIO");
  Serial.print(led_config::PIN_MIC_DIGITAL_CANDIDATE);
  Serial.print(" | TOUCH: GPIO");
  Serial.println(led_config::PIN_TOUCH_INPUT_CANDIDATE);
  Serial.print("Chipset: ");
  Serial.print(led_config::LED_CHIPSET_STATUS);
  Serial.print(" | Voltage: ");
  Serial.println(led_config::LED_VOLTAGE_STATUS);
  Serial.print("Hardware Output Armed: ");
  Serial.println(led_config::LED_HARDWARE_VERIFIED ? "YES" : "NO (SAFE DRY-RUN)");
  Serial.println("============================================================");
#endif
}

bool SerialDiagnostics::shouldLog(uint32_t nowMs) const {
  return (nowMs - lastLogMs_) >= fw_config::DIAGNOSTICS_INTERVAL_MS;
}

void SerialDiagnostics::logSnapshot(const DiagnosticSnapshot& snapshot, uint32_t nowMs) {
  lastLogMs_ = nowMs;
#if defined(ARDUINO) && !defined(UNIT_TEST)
  Serial.print("[DIAG] init(esp=");
  Serial.print(snapshot.esp32Initialized ? "ok" : "err");
  Serial.print(",led=");
  Serial.print(snapshot.ledDriverInitialized ? "ok" : "err");
  Serial.print(") px=");
  Serial.print(snapshot.pixelCount);
  Serial.print(" bright=");
  Serial.print(snapshot.brightnessCurrent);
  Serial.print("/");
  Serial.print(snapshot.brightnessTarget);
  Serial.print(" modeSlot=");
  Serial.print(snapshot.previewModeIndex);
  Serial.print(" mic(raw=");
  Serial.print(snapshot.audio.rawSample);
  Serial.print(",base=");
  Serial.print(snapshot.audio.noiseBaseline, 1);
  Serial.print(",amp=");
  Serial.print(snapshot.audio.rawAmplitude);
  Serial.print(") touch=");
  Serial.print(snapshot.touchPressed ? "HIGH" : "LOW");
  Serial.print(" valPattern=");
  Serial.println(static_cast<uint8_t>(snapshot.validationPattern));
#else
  (void)snapshot;
#endif
}

}  // namespace diagnostics
