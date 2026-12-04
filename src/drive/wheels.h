// Output of the pulse widths to the wheel servos
// Each hardware provides its own implementation (wheels_*.cpp).

#pragma once

#include "drive_logic.h"

namespace drive {

// Start the output to the wheel servos
void beginWheels();

// Write the pulse widths to the wheel servos; returns false if the write failed
bool writeWheels(const WheelPulses &pulses);

}  // namespace drive
