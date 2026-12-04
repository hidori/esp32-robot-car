#include "atom_motion.h"

#include <Wire.h>

namespace atom_motion {

namespace {

// I2C address of ATOM Motion
constexpr uint8_t kAddress = 0x38;

// I2C pins of ATOM Lite connected to ATOM Motion
constexpr int kSdaPin = 25;
constexpr int kSclPin = 21;

// I2C clock frequency [Hz]
constexpr uint32_t kFrequency = 100000;

// Register of the S1 pulse width (S1-S4 at 0x10, 0x12, 0x14, 0x16; 2 bytes, MSB first)
constexpr uint8_t kServoPulseRegister = 0x10;

// Range of the pulse width [us]
constexpr uint16_t kMinPulseUs = 500;
constexpr uint16_t kMaxPulseUs = 2500;

}  // namespace

void begin() {
  Wire.begin(kSdaPin, kSclPin, kFrequency);
}

bool setServoPulse(Servo servo, uint16_t pulse_us) {
  if (pulse_us < kMinPulseUs) {
    pulse_us = kMinPulseUs;
  } else if (pulse_us > kMaxPulseUs) {
    pulse_us = kMaxPulseUs;
  }

  const uint8_t reg = kServoPulseRegister + 2 * (static_cast<uint8_t>(servo) - 1);

  Wire.beginTransmission(kAddress);
  Wire.write(reg);
  Wire.write(static_cast<uint8_t>(pulse_us >> 8));
  Wire.write(static_cast<uint8_t>(pulse_us & 0xff));
  return Wire.endTransmission() == 0;
}

}  // namespace atom_motion
