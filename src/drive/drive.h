// Driving of the car: keeps the current action and speed, and writes them to the wheel servos

#pragma once

#include "drive_logic.h"

namespace drive {

// Start the output to the wheel servos and stop the wheels; returns false if the write failed
bool begin();

// Change the action; returns false if the write failed
bool setAction(Action action);

// Change the speed and apply it to the current action at once; returns false if the write failed
bool setSpeed(Speed speed);

// Current action
Action action();

// Current speed
Speed speed();

}  // namespace drive
