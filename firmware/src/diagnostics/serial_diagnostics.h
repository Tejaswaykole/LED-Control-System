#pragma once

#include <cstdint>
#include "led/led_driver.h"
#include "sensors/ky037_audio.h"

namespace diagnostics {

struct DiagnosticSnapshot {
  bool esp32Initialized;
  bool ledDriverInitialized;
  uint16_t pixelCount;
  uint8_t brightnessCurrent;
  uint8_t brightnessTarget;
  uint8_t previewModeIndex;  // 1..6 (touch-event preview only; Phase 4 adds engine)
  sensors::AudioTelemetry audio;
  bool touchPressed;
  led_driver::ValidationPattern validationPattern;
};

class SerialDiagnostics {
 public:
  SerialDiagnostics();

  void printStartupBanner() const;
  bool shouldLog(uint32_t nowMs) const;
  void logSnapshot(const DiagnosticSnapshot& snapshot, uint32_t nowMs);

 private:
  uint32_t lastLogMs_;
};

}  // namespace diagnostics
