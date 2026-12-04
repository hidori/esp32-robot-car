// Detection of short and long presses of a button (hardware independent)

#pragma once

#include <stdint.h>

namespace button {

// Kind of press
enum class Press : uint8_t {
  None,
  Short,  // Released before kLongPressMs
  Long,   // Held for kLongPressMs (reported once while held)
};

class PressDetector {
 public:
  // Time [ms] the raw state must stay unchanged to be accepted
  static constexpr uint32_t kDebounceMs = 30;

  // Time [ms] to hold the button for a long press
  static constexpr uint32_t kLongPressMs = 2000;

  // Feed the raw state of the button; returns the press detected at this time
  Press update(bool pressed, uint32_t now_ms);

 private:
  bool raw_ = false;
  bool stable_ = false;
  uint32_t raw_changed_ms_ = 0;
  uint32_t pressed_ms_ = 0;
  bool long_reported_ = false;
};

}  // namespace button
