#include "button.h"

#include <Arduino.h>

namespace button {

namespace {

int g_pin = -1;
bool g_active_low = true;
PressDetector g_detector;

}  // namespace

void begin(int pin, bool active_low) {
  g_pin = pin;
  g_active_low = active_low;
  pinMode(g_pin, INPUT);
}

Press poll(uint32_t now_ms) {
  if (g_pin < 0) {
    return Press::None;
  }
  const bool level = digitalRead(g_pin) == HIGH;
  const bool pressed = g_active_low ? !level : level;
  return g_detector.update(pressed, now_ms);
}

}  // namespace button
