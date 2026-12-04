// Output of the state information to the serial port (see docs/SPEC.md "シリアル出力")

#pragma once

#include <WString.h>

namespace status {

// State information (the password is never included)
struct Info {
  String mode;        // "setup" or "running"
  String sta_mac;     // MAC address of the station
  String ap_mac;      // MAC address of the AP
  String ap_ssid;     // SSID of the AP in setup mode
  String ap_ip;       // IP address of the AP; empty to omit (running mode)
  String hostname;    // mDNS host name in running mode
  String saved_ssid;  // Saved SSID; empty if not saved
  String wifi;        // "not connected", "connecting", "connected" or "unavailable"
  bool connected;     // Whether the station is connected
  String ip;          // IP address of the station (only when connected)
  int rssi;           // RSSI [dBm] (only when connected)
  String speed;       // "low", "medium" or "high"
  bool error;         // Whether an error other than WiFi has occurred
};

// Print the state information
void print(const Info &info);

}  // namespace status
