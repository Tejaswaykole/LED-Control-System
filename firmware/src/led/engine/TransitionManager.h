#pragma once

#include <cstdint>
#include "IEffect.h"

namespace led_engine {

class TransitionManager {
 public:
  TransitionManager();

  void startTransition(const FrameBuffer& fromBuffer, uint32_t nowMs, uint16_t durationMs);
  void cancel();
  bool isTransitioning() const { return active_; }

  void blend(const FrameBuffer& targetBuffer, uint32_t nowMs, FrameBuffer& outBuffer);

 private:
  bool active_;
  uint32_t startMs_;
  uint16_t durationMs_;
  FrameBuffer fromBuffer_;
};

}  // namespace led_engine
