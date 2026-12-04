#include "link_machine.h"

namespace wifi_link {

void LinkMachine::start(uint32_t now_ms) {
  phase_ = Phase::FirstAttempt;
  since_ms_ = now_ms;
}

LinkStep LinkMachine::update(bool connected, uint32_t now_ms) {
  LinkStep step = {LinkEvent::None, false, false};

  switch (phase_) {
    case Phase::FirstAttempt:
    case Phase::Retrying:
      if (connected) {
        phase_ = Phase::Connected;
        step.event = LinkEvent::Connected;
      } else if (now_ms - since_ms_ >= kConnectTimeoutMs) {
        phase_ = Phase::Waiting;
        since_ms_ = now_ms;
        step.event = LinkEvent::ConnectFailed;
        step.abort_attempt = true;
      }
      break;

    case Phase::Connected:
      if (!connected) {
        phase_ = Phase::Waiting;
        since_ms_ = now_ms;
        step.event = LinkEvent::Disconnected;
        step.abort_attempt = true;
      }
      break;

    case Phase::Waiting:
      if (connected) {
        phase_ = Phase::Connected;
        step.event = LinkEvent::Connected;
      } else if (now_ms - since_ms_ >= kRetryDelayMs) {
        phase_ = Phase::Retrying;
        since_ms_ = now_ms;
        step.start_attempt = true;
      }
      break;
  }

  return step;
}

LinkState LinkMachine::state() const {
  switch (phase_) {
    case Phase::FirstAttempt:
      return LinkState::Connecting;
    case Phase::Connected:
      return LinkState::Connected;
    case Phase::Waiting:
    case Phase::Retrying:
    default:
      return LinkState::Unavailable;
  }
}

}  // namespace wifi_link
