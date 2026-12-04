// Robot Car
//
// Operation check: repeat forward, backward and a 360-degree turn (see SPEC.md)

#include <Arduino.h>

#include "src/drive/drive.h"

namespace {

// Duration [ms] of moving forward or backward
constexpr uint32_t kMoveMs = 500;

// Duration [ms] of a 360-degree turn (tentative; adjust on the hardware)
constexpr uint32_t kTurn360Ms = 2000;

// Step of the operation check
struct Step {
  const char *name;
  void (*action)();
  uint32_t duration_ms;
};

const Step kSteps[] = {
  {"forward", drive::forward, kMoveMs},
  {"backward", drive::backward, kMoveMs},
  {"turn right 360", drive::turnRight, kTurn360Ms},
  {"forward", drive::forward, kMoveMs},
  {"backward", drive::backward, kMoveMs},
  {"turn left 360", drive::turnLeft, kTurn360Ms},
};

}  // namespace

void setup() {
  Serial.begin(115200);
  drive::begin();
}

void loop() {
  for (const Step &step : kSteps) {
    Serial.println(step.name);
    step.action();
    delay(step.duration_ms);
  }
}
