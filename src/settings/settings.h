// WiFi settings kept in the non-volatile storage

#pragma once

#include <WString.h>

namespace settings {

// SSID and password to connect to WiFi
struct WifiCredentials {
  String ssid;      // Empty if not saved
  String password;  // Empty for an AP without a password
};

// Load the saved settings (empty if not saved)
WifiCredentials load();

// Save the settings; returns false if saving failed
bool save(const WifiCredentials &credentials);

}  // namespace settings
