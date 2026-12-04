// Output to the wheel servos through M5Stack ATOM Motion

#include "wheels.h"

#include "../atom_motion/atom_motion.h"
#include "../board/board.h"

namespace drive {

namespace {

// Servo ports of the wheels
constexpr atom_motion::Servo kRightServo = atom_motion::Servo::S1;
constexpr atom_motion::Servo kLeftServo = atom_motion::Servo::S3;

}  // namespace

void beginWheels() {
  atom_motion::begin(board::kI2cSdaPin, board::kI2cSclPin);
}

bool writeWheels(const WheelPulses &pulses) {
  const bool right_ok = atom_motion::setServoPulse(kRightServo, pulses.right_us);
  const bool left_ok = atom_motion::setServoPulse(kLeftServo, pulses.left_us);
  return right_ok && left_ok;
}

}  // namespace drive
