// Button on the board

#pragma once

#include <stdint.h>

#include "press_detector.h"

namespace button {

// Start reading the button on the pin
void begin(int pin, bool active_low);

// Read the button and return the press detected at this time
Press poll(uint32_t now_ms);

}  // namespace button
