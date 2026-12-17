#pragma once

#include <cstdint>

/**
 * ============================================================================
 * LED Control System — Firmware Behavior & Safety Configuration (Phase 3)
 * ============================================================================
 */

namespace fw_config {

constexpr const char* FIRMWARE_VERSION = "0.3.0-phase3";
constexpr const char* TARGET_BOARD_NAME = "ESP32 DevKit V1 (ESP32-WROOM-32)";
constexpr uint32_t SERIAL_BAUD_RATE = 115200;

// --- Brightness Management ---
// NOTE: 155/255 is a software setting, NOT a guarantee of safe optical brightness
// or safe electrical power consumption. Verify PSU & current limits in hardware.
constexpr uint8_t BRIGHTNESS_STARTUP = 0;
constexpr uint8_t BRIGHTNESS_DEFAULT_TARGET = 155;
constexpr uint8_t BRIGHTNESS_MAX_CEILING = 200;
constexpr uint8_t BRIGHTNESS_VALIDATION_SAFE = 32;  // Low-brightness hardware test cap
constexpr uint32_t BRIGHTNESS_RAMP_INTERVAL_MS = 15;
constexpr uint8_t BRIGHTNESS_RAMP_STEP = 4;

// --- KY-037 Microphone Sampling ---
constexpr uint32_t MIC_SAMPLE_INTERVAL_MS = 5;
constexpr uint16_t MIC_ADC_MAX = 4095;  // ESP32 12-bit ADC
constexpr uint16_t MIC_NOISE_THRESHOLD_DEFAULT = 45;
constexpr uint8_t MIC_SENSITIVITY_DEFAULT = 165;
constexpr float MIC_BASELINE_ALPHA = 0.02f;
constexpr float MIC_ENVELOPE_ALPHA = 0.25f;

// --- Capacitive Touch Debouncing ---
constexpr uint32_t TOUCH_DEBOUNCE_MS = 35;

// --- Diagnostics & Validation ---
constexpr uint32_t DIAGNOSTICS_INTERVAL_MS = 1000;
constexpr uint32_t SEQUENTIAL_TEST_STEP_MS = 120;

}  // namespace fw_config
