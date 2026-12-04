#include "led_pattern.h"

namespace led {

namespace {

constexpr Rgb kOff = {0, 0, 0};
constexpr Rgb kBlue = {0, 0, kLevel};
constexpr Rgb kGreen = {0, kLevel, 0};
constexpr Rgb kYellow = {kLevel, kLevel, 0};
constexpr Rgb kRed = {kLevel, 0, 0};

Rgb blink(const Rgb &color, uint32_t now_ms) {
  return (now_ms / kBlinkHalfPeriodMs) % 2 == 0 ? color : kOff;
}

}  // namespace

Rgb colorAt(Indication indication, uint32_t now_ms) {
  switch (indication) {
    case Indication::Setup:
      return kBlue;
    case Indication::Connecting:
      return blink(kBlue, now_ms);
    case Indication::Connected:
      return kGreen;
    case Indication::WifiUnavailable:
      return blink(kYellow, now_ms);
    case Indication::Error:
    default:
      return blink(kRed, now_ms);
  }
}

}  // namespace led
