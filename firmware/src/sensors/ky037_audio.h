#pragma once

#include <cstdint>

namespace sensors {

struct AudioTelemetry {
  uint16_t rawSample;
  float noiseBaseline;
  uint16_t rawAmplitude;
  float filteredAmplitude;
  bool aboveNoiseThreshold;
};

class Ky037Audio {
 public:
  Ky037Audio();

  void begin();
  void setSamplingIntervalMs(uint32_t intervalMs);
  void setNoiseThreshold(uint16_t threshold);
  void setSensitivity(uint8_t sensitivity);

  bool shouldSample(uint32_t nowMs) const;
  AudioTelemetry processSample(uint16_t rawAdc, uint32_t nowMs);
  const AudioTelemetry& latest() const { return latest_; }

 private:
  uint32_t sampleIntervalMs_;
  uint32_t lastSampleMs_;
  uint16_t noiseThreshold_;
  uint8_t sensitivity_;
  bool baselineSeeded_;
  AudioTelemetry latest_;
};

}  // namespace sensors
