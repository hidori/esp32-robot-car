#include "settings.h"

#include <Preferences.h>

namespace settings {

namespace {

constexpr const char *kNamespace = "robot-car";
constexpr const char *kSsidKey = "ssid";
constexpr const char *kPasswordKey = "password";

}  // namespace

WifiCredentials load() {
  WifiCredentials credentials;
  Preferences preferences;
  if (!preferences.begin(kNamespace, true)) {
    return credentials;  // Nothing saved yet
  }
  credentials.ssid = preferences.getString(kSsidKey, "");
  credentials.password = preferences.getString(kPasswordKey, "");
  preferences.end();
  return credentials;
}

bool save(const WifiCredentials &credentials) {
  Preferences preferences;
  if (!preferences.begin(kNamespace, false)) {
    return false;
  }
  // putString() returns the length written, or 0 on failure
  const bool ssid_ok = preferences.putString(kSsidKey, credentials.ssid) == credentials.ssid.length();
  const bool password_ok = preferences.putString(kPasswordKey, credentials.password) == credentials.password.length();
  preferences.end();
  return ssid_ok && password_ok;
}

}  // namespace settings
