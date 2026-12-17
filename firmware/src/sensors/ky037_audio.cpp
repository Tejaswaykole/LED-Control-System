#include "ky037_audio.h"
#include <cmath>
#include "firmware_config.h"
#include "hardware_config.h"

#if defined(ARDUINO) && !defined(UNIT_TEST)
#include <Arduino.h>
#endif

namespace sensors {

Ky037Audio::Ky037Audio()
    : sampleIntervalMs_(fw_config::MIC_SAMPLE_INTERVAL_MS),
      lastSampleMs_(0),
      noiseThreshold_(fw_config::MIC_NOISE_THRESHOLD_DEFAULT),
      sensitivity_(fw_config::MIC_SENSITIVITY_DEFAULT),
      baselineSeeded_(false),
      latest_{0, 2048.0f, 0, 0.0f, false} {}

void Ky037Audio::begin() {
#if defined(ARDUINO) && !defined(UNIT_TEST)
  if (led_config::KY037_VOLTAGE_VERIFIED) {
    pinMode(led_config::PIN_MIC_ANALOG_CANDIDATE, INPUT);
  }
#endif
  baselineSeeded_ = false;
  latest_ = {0, 2048.0f, 0, 0.0f, false};
}

void Ky037Audio::setSamplingIntervalMs(uint32_t intervalMs) {
  sampleIntervalMs_ = intervalMs < 1 ? 1 : intervalMs;
}

void Ky037Audio::setNoiseThreshold(uint16_t threshold) {
  noiseThreshold_ = threshold;
}

void Ky037Audio::setSensitivity(uint8_t sensitivity) {
  sensitivity_ = sensitivity;
}

bool Ky037Audio::shouldSample(uint32_t nowMs) const {
  return (nowMs - lastSampleMs_) >= sampleIntervalMs_;
}

AudioTelemetry Ky037Audio::processSample(uint16_t rawAdc, uint32_t nowMs) {
  lastSampleMs_ = nowMs;
  const uint16_t clamped =
      rawAdc > fw_config::MIC_ADC_MAX ? fw_config::MIC_ADC_MAX : rawAdc;

  if (!baselineSeeded_) {
    latest_.noiseBaseline = static_cast<float>(clamped);
    baselineSeeded_ = true;
  } else {
    latest_.noiseBaseline =
        (1.0f - fw_config::MIC_BASELINE_ALPHA) * latest_.noiseBaseline +
        fw_config::MIC_BASELINE_ALPHA * static_cast<float>(clamped);
  }

  const float delta = std::fabs(static_cast<float>(clamped) - latest_.noiseBaseline);
  const uint16_t rawAmp = static_cast<uint16_t>(delta);
  const bool above = rawAmp > noiseThreshold_;

  const float gain = 0.25f + (static_cast<float>(sensitivity_) / 255.0f) * 1.75f;
  const float gated = above ? (delta - static_cast<float>(noiseThreshold_)) * gain : 0.0f;

  latest_.rawSample = clamped;
  latest_.rawAmplitude = rawAmp;
  latest_.filteredAmplitude =
      (1.0f - fw_config::MIC_ENVELOPE_ALPHA) * latest_.filteredAmplitude +
      fw_config::MIC_ENVELOPE_ALPHA * gated;
  latest_.aboveNoiseThreshold = above;

  return latest_;
}

}  // namespace sensors
