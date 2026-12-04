#include "press_detector.h"

namespace button {

Press PressDetector::update(bool pressed, uint32_t now_ms) {
  if (pressed != raw_) {
    raw_ = pressed;
    raw_changed_ms_ = now_ms;
  }

  if (raw_ != stable_ && now_ms - raw_changed_ms_ >= kDebounceMs) {
    stable_ = raw_;
    if (stable_) {
      pressed_ms_ = now_ms;
      long_reported_ = false;
      return Press::None;
    }
    return long_reported_ ? Press::None : Press::Short;
  }

  if (stable_ && !long_reported_ && now_ms - pressed_ms_ >= kLongPressMs) {
    long_reported_ = true;
    return Press::Long;
  }

  return Press::None;
}

}  // namespace button
