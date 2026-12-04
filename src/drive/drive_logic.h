// Actions and speeds of the car, and the pulse widths of the wheel servos for them
// (hardware independent)

#pragma once

#include <stdint.h>

namespace drive {

// Action of the car
enum class Action : uint8_t {
  Stop,
  Forward,
  Backward,
  TurnRight,
  TurnLeft,
};

// Speed of the car
enum class Speed : uint8_t {
  Low,
  Medium,
  High,
};

// Pulse widths [us] of the wheel servos
struct WheelPulses {
  uint16_t right_us;
  uint16_t left_us;
};

// Pulse widths of the wheel servos for the action at the speed
WheelPulses computePulses(Action action, Speed speed);

// Name of the action used in the Web API ("stop", "forward", "backward", "right", "left")
const char *toString(Action action);

// Name of the speed used in the Web API ("low", "medium", "high")
const char *toString(Speed speed);

// Parse the name of the action; returns false if the name is unknown
bool parseAction(const char *name, Action *action);

// Parse the name of the speed; returns false if the name is unknown
bool parseSpeed(const char *name, Speed *speed);

}  // namespace drive
