// State machine of the WiFi station connection: timeout, retry and reconnection
// (hardware independent)

#pragma once

#include <stdint.h>

namespace wifi_link {

// State of the connection seen from outside
enum class LinkState : uint8_t {
  Connecting,   // First attempt in progress
  Connected,    // Connected
  Unavailable,  // Could not connect or disconnected; waiting for or attempting a retry
};

// Event to report
enum class LinkEvent : uint8_t {
  None,
  Connected,      // Connected
  ConnectFailed,  // An attempt timed out
  Disconnected,   // Lost the connection
};

// Result of an update
struct LinkStep {
  LinkEvent event;
  bool start_attempt;  // The caller should start an attempt to connect
  bool abort_attempt;  // The caller should abort the attempt or the connection
};

class LinkMachine {
 public:
  // Time [ms] an attempt may take before it is treated as failed
  static constexpr uint32_t kConnectTimeoutMs = 10000;

  // Time [ms] to wait after a failed attempt or a disconnection before the next attempt
  static constexpr uint32_t kRetryDelayMs = 5000;

  // Begin the first attempt (the caller starts connecting at the same time)
  void start(uint32_t now_ms);

  // Feed whether the station is connected now
  LinkStep update(bool connected, uint32_t now_ms);

  LinkState state() const;

 private:
  enum class Phase : uint8_t {
    FirstAttempt,
    Connected,
    Waiting,
    Retrying,
  };

  Phase phase_ = Phase::FirstAttempt;
  uint32_t since_ms_ = 0;
};

}  // namespace wifi_link
