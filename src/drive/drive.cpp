#include "drive.h"

#include "wheels.h"

namespace drive {

namespace {

Action g_action = Action::Stop;
Speed g_speed = Speed::Medium;

bool apply() {
  return writeWheels(computePulses(g_action, g_speed));
}

}  // namespace

bool begin() {
  beginWheels();
  g_action = Action::Stop;
  return apply();
}

bool setAction(Action action) {
  g_action = action;
  return apply();
}

bool setSpeed(Speed speed) {
  g_speed = speed;
  return apply();
}

Action action() {
  return g_action;
}

Speed speed() {
  return g_speed;
}

}  // namespace drive
