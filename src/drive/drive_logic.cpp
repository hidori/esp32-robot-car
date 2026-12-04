#include "drive_logic.h"

#include <string.h>

namespace drive {

namespace {

// Pulse width [us] that stops the servo (adjust on the hardware)
constexpr int kStopPulseUs = 1500;

// Offset [us] of the pulse width from kStopPulseUs for each speed
// (measured on the hardware: the wheels do not turn at 100 and turn at 125 in both directions)
constexpr int kLowOffsetUs = 150;
constexpr int kMediumOffsetUs = 300;
constexpr int kHighOffsetUs = 600;

// Sign of the offset that rolls each wheel forward (+1 or -1)
// The servos face each other, so the signs are opposite. Flip them to match the hardware.
constexpr int kRightForward = -1;
constexpr int kLeftForward = 1;

struct ActionName {
  Action action;
  const char *name;
};

constexpr ActionName kActionNames[] = {
  {Action::Stop, "stop"},
  {Action::Forward, "forward"},
  {Action::Backward, "backward"},
  {Action::TurnRight, "right"},
  {Action::TurnLeft, "left"},
};

struct SpeedName {
  Speed speed;
  const char *name;
};

constexpr SpeedName kSpeedNames[] = {
  {Speed::Low, "low"},
  {Speed::Medium, "medium"},
  {Speed::High, "high"},
};

int offsetUs(Speed speed) {
  switch (speed) {
    case Speed::Low:
      return kLowOffsetUs;
    case Speed::High:
      return kHighOffsetUs;
    case Speed::Medium:
    default:
      return kMediumOffsetUs;
  }
}

// Pulse widths to roll each wheel: +1 forward, -1 backward, 0 stop
WheelPulses roll(int right, int left, Speed speed) {
  const int offset = offsetUs(speed);
  return {
    static_cast<uint16_t>(kStopPulseUs + right * kRightForward * offset),
    static_cast<uint16_t>(kStopPulseUs + left * kLeftForward * offset),
  };
}

}  // namespace

WheelPulses computePulses(Action action, Speed speed) {
  switch (action) {
    case Action::Forward:
      return roll(1, 1, speed);
    case Action::Backward:
      return roll(-1, -1, speed);
    case Action::TurnRight:
      return roll(-1, 1, speed);
    case Action::TurnLeft:
      return roll(1, -1, speed);
    case Action::Stop:
    default:
      return roll(0, 0, speed);
  }
}

const char *toString(Action action) {
  for (const ActionName &entry : kActionNames) {
    if (entry.action == action) {
      return entry.name;
    }
  }
  return "stop";
}

const char *toString(Speed speed) {
  for (const SpeedName &entry : kSpeedNames) {
    if (entry.speed == speed) {
      return entry.name;
    }
  }
  return "medium";
}

bool parseAction(const char *name, Action *action) {
  if (name == nullptr) {
    return false;
  }
  for (const ActionName &entry : kActionNames) {
    if (strcmp(entry.name, name) == 0) {
      *action = entry.action;
      return true;
    }
  }
  return false;
}

bool parseSpeed(const char *name, Speed *speed) {
  if (name == nullptr) {
    return false;
  }
  for (const SpeedName &entry : kSpeedNames) {
    if (strcmp(entry.name, name) == 0) {
      *speed = entry.speed;
      return true;
    }
  }
  return false;
}

}  // namespace drive
