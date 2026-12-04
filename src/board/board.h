// Pin assignments of the target boards

#pragma once

namespace board {

#if defined(ARDUINO_M5STACK_ATOM)

// M5Stack Atom Lite
constexpr int kButtonPin = 39;           // Front button
constexpr bool kButtonActiveLow = true;  // Assumed: the button pulls the pin low (check on the hardware)
constexpr int kRgbLedPin = 27;           // SK6812
constexpr int kI2cSdaPin = 25;           // I2C to Atom Motion
constexpr int kI2cSclPin = 21;

#else
#error "Unsupported board: add its pin assignments to src/board/board.h"
#endif

}  // namespace board
