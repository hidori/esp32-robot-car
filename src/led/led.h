// Status LED (one RGB LED such as SK6812 or WS2812)

#pragma once

#include <stdint.h>

#include "led_pattern.h"

namespace led {

// Start driving the LED on the pin (turned off)
void begin(int pin);

// Show the state at the time (writes to the LED only when the color changes)
void show(Indication indication, uint32_t now_ms);

}  // namespace led
