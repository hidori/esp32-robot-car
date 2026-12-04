// Driving of the car with the right and left wheels

#pragma once

namespace drive {

// Start ATOM Motion and stop the wheels
void begin();

// Move forward
void forward();

// Move backward
void backward();

// Turn right on the spot
void turnRight();

// Turn left on the spot
void turnLeft();

// Stop the wheels
void stop();

}  // namespace drive
