#pragma once

#include <cstdint>

/**
 * ============================================================================
 * LED Control System — Centralized Hardware Configuration (Phase 3)
 * ============================================================================
 * Target Controller: ESP32 DevKit V1 (ESP32-WROOM-32)
 *
 * IMPORTANT SAFETY NOTICE:
 * - Pin assignments below are CANDIDATES, NOT confirmed final wiring.
 * - GPIO16 and GPIO18 are NOT interchangeable; verify physical wiring before use.
 * - Do NOT energize LED strip or connect sensors until voltage, chipset,
 *   color order, and current capacity are verified per docs/HARDWARE_VALIDATION.md.
 */

namespace led_config {

// --- Verification Gates (Keep false until physical hardware is verified) ---
constexpr bool LED_HARDWARE_VERIFIED = false;
constexpr bool KY037_VOLTAGE_VERIFIED = false;
constexpr bool TOUCH_MODULE_VERIFIED = false;

// --- Confirmed LED Layout ---
constexpr uint16_t LED_PIXEL_COUNT = 92;
constexpr uint16_t LED_START_REFERENCE_INDEX = 7;  // Near middle of top edge

// --- Unconfirmed Perimeter Estimates (15 + 30 + 15 + 30 = 90; 2 pixels unmapped) ---
constexpr uint16_t ESTIMATED_TOP_PIXELS = 15;
constexpr uint16_t ESTIMATED_RIGHT_PIXELS = 30;
constexpr uint16_t ESTIMATED_BOTTOM_PIXELS = 15;
constexpr uint16_t ESTIMATED_LEFT_PIXELS = 30;
constexpr uint16_t UNMAPPED_PIXEL_DELTA = 2;  // Must be located via physical sequential test

// --- Candidate GPIO Pin Assignments (Verify before energizing) ---
constexpr uint8_t PIN_LED_DATA_CANDIDATE = 18;      // Candidate LED data pin (NOT GPIO16)
constexpr uint8_t PIN_MIC_ANALOG_CANDIDATE = 34;    // Candidate KY-037 AO (ADC1_CH6, input-only)
constexpr uint8_t PIN_MIC_DIGITAL_CANDIDATE = 27;   // Optional KY-037 DO
constexpr uint8_t PIN_TOUCH_INPUT_CANDIDATE = 25;   // Candidate capacitive touch output

// --- Unverified LED Chipset / Color Order Placeholders ---
// Do NOT assume WS2812B/SK6812 or GRB/RGB until inspected on physical strip.
constexpr const char* LED_CHIPSET_STATUS = "UNVERIFIED (Verify in Phase 3)";
constexpr const char* LED_VOLTAGE_STATUS = "UNVERIFIED (5V vs 12V TBD)";

// --- Touch Sensor Polarity (Configurable once module is verified) ---
constexpr bool TOUCH_ACTIVE_HIGH = true;

}  // namespace led_config
