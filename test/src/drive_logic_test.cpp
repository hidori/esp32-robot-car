#include "../../src/drive/drive_logic.h"

#include <gtest/gtest.h>

using drive::Action;
using drive::Speed;
using drive::WheelPulses;

TEST(DriveLogicTest, StopIsNeutralAtAnySpeed) {
  for (Speed speed : {Speed::Low, Speed::Medium, Speed::High}) {
    const WheelPulses pulses = drive::computePulses(Action::Stop, speed);
    EXPECT_EQ(1500, pulses.right_us);
    EXPECT_EQ(1500, pulses.left_us);
  }
}

// The directions match the hardware checked with the operation check sketch
TEST(DriveLogicTest, ForwardAtMediumSpeed) {
  const WheelPulses pulses = drive::computePulses(Action::Forward, Speed::Medium);
  EXPECT_EQ(1200, pulses.right_us);
  EXPECT_EQ(1800, pulses.left_us);
}

TEST(DriveLogicTest, BackwardIsOppositeOfForward) {
  const WheelPulses pulses = drive::computePulses(Action::Backward, Speed::Medium);
  EXPECT_EQ(1800, pulses.right_us);
  EXPECT_EQ(1200, pulses.left_us);
}

TEST(DriveLogicTest, TurnRightRollsRightWheelBackwardAndLeftWheelForward) {
  const WheelPulses pulses = drive::computePulses(Action::TurnRight, Speed::Medium);
  EXPECT_EQ(1800, pulses.right_us);
  EXPECT_EQ(1800, pulses.left_us);
}

TEST(DriveLogicTest, TurnLeftRollsRightWheelForwardAndLeftWheelBackward) {
  const WheelPulses pulses = drive::computePulses(Action::TurnLeft, Speed::Medium);
  EXPECT_EQ(1200, pulses.right_us);
  EXPECT_EQ(1200, pulses.left_us);
}

TEST(DriveLogicTest, SpeedChangesOffset) {
  EXPECT_EQ(1350, drive::computePulses(Action::Forward, Speed::Low).right_us);
  EXPECT_EQ(1200, drive::computePulses(Action::Forward, Speed::Medium).right_us);
  EXPECT_EQ(900, drive::computePulses(Action::Forward, Speed::High).right_us);
}

TEST(DriveLogicTest, ActionNamesRoundTrip) {
  for (Action action : {Action::Stop, Action::Forward, Action::Backward, Action::TurnRight, Action::TurnLeft}) {
    Action parsed = Action::Stop;
    ASSERT_TRUE(drive::parseAction(drive::toString(action), &parsed));
    EXPECT_EQ(action, parsed);
  }
  EXPECT_STREQ("right", drive::toString(Action::TurnRight));
  EXPECT_STREQ("left", drive::toString(Action::TurnLeft));
}

TEST(DriveLogicTest, SpeedNamesRoundTrip) {
  for (Speed speed : {Speed::Low, Speed::Medium, Speed::High}) {
    Speed parsed = Speed::Medium;
    ASSERT_TRUE(drive::parseSpeed(drive::toString(speed), &parsed));
    EXPECT_EQ(speed, parsed);
  }
}

TEST(DriveLogicTest, UnknownNamesAreRejected) {
  Action action = Action::Forward;
  EXPECT_FALSE(drive::parseAction("jump", &action));
  EXPECT_FALSE(drive::parseAction("", &action));
  EXPECT_FALSE(drive::parseAction(nullptr, &action));
  EXPECT_EQ(Action::Forward, action);

  Speed speed = Speed::Low;
  EXPECT_FALSE(drive::parseSpeed("fast", &speed));
  EXPECT_FALSE(drive::parseSpeed(nullptr, &speed));
  EXPECT_EQ(Speed::Low, speed);
}
