// Colors of the status LED (hardware independent)

#pragma once

#include <stdint.h>

namespace led {

// State shown by the LED
enum class Indication : uint8_t {
  Setup,            // Setup mode: blue, steady
  Connecting,       // Running mode, connecting to WiFi: blue, blinking
  Connected,        // Running mode, connected: green, steady
  WifiUnavailable,  // Running mode, cannot connect or disconnected (including retries): yellow, blinking
  Error,            // Error other than WiFi: red, blinking
};

// Color of the LED
struct Rgb {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

inline bool operator==(const Rgb &a, const Rgb &b) {
  return a.r == b.r && a.g == b.g && a.b == b.b;
}

inline bool operator!=(const Rgb &a, const Rgb &b) {
  return !(a == b);
}

// Time [ms] the LED stays on, and then off, while blinking
constexpr uint32_t kBlinkHalfPeriodMs = 500;

// Brightness of each color component (0-255)
constexpr uint8_t kLevel = 32;

// Color of the LED for the state at the time
Rgb colorAt(Indication indication, uint32_t now_ms);

}  // namespace led
