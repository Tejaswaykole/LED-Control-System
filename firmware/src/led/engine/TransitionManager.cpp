#include "TransitionManager.h"

namespace led_engine {

TransitionManager::TransitionManager()
    : active_(false), startMs_(0), durationMs_(450), fromBuffer_{} {}

void TransitionManager::startTransition(const FrameBuffer& fromBuffer,
                                        uint32_t nowMs,
                                        uint16_t durationMs) {
  fromBuffer_ = fromBuffer;
  startMs_ = nowMs;
  durationMs_ = durationMs < 50 ? 50 : durationMs;
  active_ = true;
}

void TransitionManager::cancel() {
  active_ = false;
}

void TransitionManager::blend(const FrameBuffer& targetBuffer,
                              uint32_t nowMs,
                              FrameBuffer& outBuffer) {
  if (!active_) {
    outBuffer = targetBuffer;
    return;
  }

  const uint32_t elapsed = nowMs - startMs_;
  if (elapsed >= durationMs_) {
    active_ = false;
    outBuffer = targetBuffer;
    return;
  }

  const uint8_t t = static_cast<uint8_t>((elapsed * 255) / durationMs_);
  for (size_t i = 0; i < outBuffer.size(); ++i) {
    outBuffer[i] = lerpColor(fromBuffer_[i], targetBuffer[i], t);
  }
}

}  // namespace led_engine
