#include "led.h"

#include <Arduino.h>

namespace led {

namespace {

int g_pin = -1;
Rgb g_current = {0, 0, 0};

void write(const Rgb &color) {
  rgbLedWrite(g_pin, color.r, color.g, color.b);
  g_current = color;
}

}  // namespace

void begin(int pin) {
  g_pin = pin;
  write({0, 0, 0});
}

void show(Indication indication, uint32_t now_ms) {
  if (g_pin < 0) {
    return;
  }
  const Rgb color = colorAt(indication, now_ms);
  if (color != g_current) {
    write(color);
  }
}

}  // namespace led
