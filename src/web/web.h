// Web UI and Web API (see docs/SPEC.md "Web API")

#pragma once

#include <WString.h>

#include <functional>

#include "../drive/drive_logic.h"

namespace web {

// Set of pages and APIs to serve
enum class Site : uint8_t {
  Setup,    // Setup mode
  Running,  // Running mode
};

// Handlers provided by the application
struct Callbacks {
  // JSON object of the state, including "ok":true
  std::function<String()> status_json;
  // Change the action; returns false if it failed
  std::function<bool(drive::Action)> set_action;
  // Change the speed; returns false if it failed
  std::function<bool(drive::Speed)> set_speed;
  // Load the saved WiFi settings (empty if not saved)
  std::function<void(String *ssid, String *password)> load_settings;
  // Save the WiFi settings; returns false if it failed
  std::function<bool(const String &ssid, const String &password)> save_settings;
};

// Start serving the site on port 80
void begin(Site site, const Callbacks &callbacks);

// Stop serving
void end();

// Handle the pending requests (call from loop())
void handle();

}  // namespace web
