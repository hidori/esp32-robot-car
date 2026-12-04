#include "wifi_link.h"

#include <WiFi.h>

namespace wifi_link {

namespace {

LinkMachine g_machine;
String g_ssid;
String g_password;
bool g_active = false;

void startAttempt() {
  if (g_ssid.isEmpty()) {
    return;  // Nothing to connect to; the attempt times out
  }
  WiFi.disconnect();
  WiFi.begin(g_ssid.c_str(), g_password.isEmpty() ? nullptr : g_password.c_str());
}

}  // namespace

void begin(const String &ssid, const String &password, uint32_t now_ms) {
  g_ssid = ssid;
  g_password = password;
  g_active = true;
  WiFi.setAutoReconnect(false);  // Retries are done by LinkMachine
  g_machine.start(now_ms);
  startAttempt();
}

void end() {
  g_active = false;
  WiFi.disconnect();
}

LinkEvent update(uint32_t now_ms) {
  if (!g_active) {
    return LinkEvent::None;
  }
  const LinkStep step = g_machine.update(WiFi.status() == WL_CONNECTED, now_ms);
  if (step.abort_attempt) {
    WiFi.disconnect();
  }
  if (step.start_attempt) {
    startAttempt();
  }
  return step.event;
}

LinkState state() {
  return g_machine.state();
}

}  // namespace wifi_link
