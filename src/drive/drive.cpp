#include "drive.h"

#include "../atom_motion/atom_motion.h"

namespace drive {

namespace {

// Servo ports of the wheels
constexpr atom_motion::Servo kRightServo = atom_motion::Servo::S1;
constexpr atom_motion::Servo kLeftServo = atom_motion::Servo::S3;

// Pulse width [us] that stops the servo (adjust on the hardware)
constexpr int kStopPulseUs = 1500;

// Offset [us] of the pulse width from kStopPulseUs while driving
constexpr int kSpeedOffsetUs = 200;

// Sign of the offset that rolls each wheel forward (+1 or -1)
// The servos face each other, so the signs are opposite. Flip them to match the hardware.
constexpr int kRightForward = -1;
constexpr int kLeftForward = 1;

// Roll each wheel: +1 forward, -1 backward, 0 stop
void roll(int right, int left) {
  atom_motion::setServoPulse(kRightServo, kStopPulseUs + right * kRightForward * kSpeedOffsetUs);
  atom_motion::setServoPulse(kLeftServo, kStopPulseUs + left * kLeftForward * kSpeedOffsetUs);
}

}  // namespace

void begin() {
  atom_motion::begin();
  stop();
}

void forward() {
  roll(1, 1);
}

void backward() {
  roll(-1, -1);
}

void turnRight() {
  roll(-1, 1);
}

void turnLeft() {
  roll(1, -1);
}

void stop() {
  roll(0, 0);
}

}  // namespace drive
