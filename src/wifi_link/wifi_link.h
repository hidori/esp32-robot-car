// WiFi station connection with timeout, retry and reconnection (see docs/SPEC.md "WiFi 接続")
// The caller sets WiFi to station mode before begin().

#pragma once

#include <WString.h>
#include <stdint.h>

#include "link_machine.h"

namespace wifi_link {

// Start connecting to the AP
void begin(const String &ssid, const String &password, uint32_t now_ms);

// Stop connecting and disconnect
void end();

// Advance the connection; returns the event that happened
LinkEvent update(uint32_t now_ms);

// Current state of the connection
LinkState state();

}  // namespace wifi_link
