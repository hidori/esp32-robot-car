#include "../../src/wifi_link/link_machine.h"

#include <gtest/gtest.h>

using wifi_link::LinkEvent;
using wifi_link::LinkMachine;
using wifi_link::LinkState;
using wifi_link::LinkStep;

namespace {

constexpr uint32_t kTimeout = LinkMachine::kConnectTimeoutMs;
constexpr uint32_t kRetry = LinkMachine::kRetryDelayMs;

}  // namespace

TEST(LinkMachineTest, ConnectsOnFirstAttempt) {
  LinkMachine machine;
  machine.start(0);
  EXPECT_EQ(LinkState::Connecting, machine.state());

  LinkStep step = machine.update(false, 3000);
  EXPECT_EQ(LinkEvent::None, step.event);
  EXPECT_EQ(LinkState::Connecting, machine.state());

  step = machine.update(true, 4000);
  EXPECT_EQ(LinkEvent::Connected, step.event);
  EXPECT_FALSE(step.start_attempt);
  EXPECT_FALSE(step.abort_attempt);
  EXPECT_EQ(LinkState::Connected, machine.state());
}

TEST(LinkMachineTest, FirstAttemptTimesOutAfter10Seconds) {
  LinkMachine machine;
  machine.start(1000);
  EXPECT_EQ(LinkEvent::None, machine.update(false, 1000 + kTimeout - 1).event);

  const LinkStep step = machine.update(false, 1000 + kTimeout);
  EXPECT_EQ(LinkEvent::ConnectFailed, step.event);
  EXPECT_TRUE(step.abort_attempt);
  EXPECT_FALSE(step.start_attempt);
  EXPECT_EQ(LinkState::Unavailable, machine.state());
}

TEST(LinkMachineTest, RetriesFiveSecondsAfterFailureAndStaysUnavailable) {
  LinkMachine machine;
  machine.start(0);
  machine.update(false, kTimeout);  // Failed at 10 s

  EXPECT_FALSE(machine.update(false, kTimeout + kRetry - 1).start_attempt);
  const LinkStep step = machine.update(false, kTimeout + kRetry);
  EXPECT_TRUE(step.start_attempt);
  EXPECT_EQ(LinkEvent::None, step.event);
  EXPECT_EQ(LinkState::Unavailable, machine.state());  // Yellow while retrying
}

TEST(LinkMachineTest, RetryTimesOutAndWaitsAgain) {
  LinkMachine machine;
  machine.start(0);
  machine.update(false, kTimeout);                        // Failed
  machine.update(false, kTimeout + kRetry);               // Retry started
  const uint32_t retry_started = kTimeout + kRetry;
  EXPECT_EQ(LinkEvent::None, machine.update(false, retry_started + kTimeout - 1).event);
  const LinkStep failed = machine.update(false, retry_started + kTimeout);
  EXPECT_EQ(LinkEvent::ConnectFailed, failed.event);
  EXPECT_TRUE(failed.abort_attempt);
  EXPECT_TRUE(machine.update(false, retry_started + kTimeout + kRetry).start_attempt);
}

TEST(LinkMachineTest, ConnectsOnRetry) {
  LinkMachine machine;
  machine.start(0);
  machine.update(false, kTimeout);
  machine.update(false, kTimeout + kRetry);
  const LinkStep step = machine.update(true, kTimeout + kRetry + 2000);
  EXPECT_EQ(LinkEvent::Connected, step.event);
  EXPECT_EQ(LinkState::Connected, machine.state());
}

TEST(LinkMachineTest, DisconnectionWaitsThenRetries) {
  LinkMachine machine;
  machine.start(0);
  machine.update(true, 1000);  // Connected

  const LinkStep lost = machine.update(false, 60000);
  EXPECT_EQ(LinkEvent::Disconnected, lost.event);
  EXPECT_TRUE(lost.abort_attempt);
  EXPECT_EQ(LinkState::Unavailable, machine.state());

  EXPECT_FALSE(machine.update(false, 60000 + kRetry - 1).start_attempt);
  EXPECT_TRUE(machine.update(false, 60000 + kRetry).start_attempt);
}

TEST(LinkMachineTest, StartResetsToFirstAttempt) {
  LinkMachine machine;
  machine.start(0);
  machine.update(false, kTimeout);
  ASSERT_EQ(LinkState::Unavailable, machine.state());
  machine.start(20000);
  EXPECT_EQ(LinkState::Connecting, machine.state());
  EXPECT_EQ(LinkEvent::None, machine.update(false, 20000 + kTimeout - 1).event);
}
