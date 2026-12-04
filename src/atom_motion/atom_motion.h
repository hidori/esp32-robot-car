// Driver of M5Stack ATOM Motion (K053) over I2C

#pragma once

#include <stdint.h>

namespace atom_motion {

// Servo port on ATOM Motion
enum class Servo : uint8_t {
  S1 = 1,
  S2 = 2,
  S3 = 3,
  S4 = 4,
};

// Start the I2C bus to ATOM Motion on the pins
void begin(int sda_pin, int scl_pin);

// Set the pulse width [us] of the servo (clamped to 500-2500)
// Returns true if ATOM Motion acknowledged the write
bool setServoPulse(Servo servo, uint16_t pulse_us);

}  // namespace atom_motion
