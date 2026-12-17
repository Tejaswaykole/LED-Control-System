#pragma once

#include <cstdint>

namespace input {

class TouchSensor {
 public:
  explicit TouchSensor(bool activeHigh = true, uint32_t debounceMs = 35);

  void begin();
  void setActiveHigh(bool activeHigh);
  bool isActiveHigh() const { return activeHigh_; }

  // Returns true exactly once per clean debounced touch press (edge-triggered)
  bool update(bool rawPinState, uint32_t nowMs);
  bool isPressed() const { return stablePressed_; }

 private:
  bool activeHigh_;
  uint32_t debounceMs_;
  bool lastRawPressed_;
  bool stablePressed_;
  uint32_t lastChangeMs_;
};

}  // namespace input
