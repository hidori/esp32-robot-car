#include "status.h"

#include <Arduino.h>

namespace status {

void print(const Info &info) {
  Serial.println("--- status ---");
  Serial.printf("mode       : %s\n", info.mode.c_str());
  Serial.printf("STA MAC    : %s\n", info.sta_mac.c_str());
  Serial.printf("AP MAC     : %s\n", info.ap_mac.c_str());
  Serial.printf("AP SSID    : %s\n", info.ap_ssid.c_str());
  if (!info.ap_ip.isEmpty()) {
    Serial.printf("AP IP      : %s\n", info.ap_ip.c_str());
  }
  Serial.printf("hostname   : %s.local\n", info.hostname.c_str());
  Serial.printf("saved SSID : %s\n", info.saved_ssid.isEmpty() ? "(not saved)" : info.saved_ssid.c_str());
  Serial.printf("WiFi       : %s\n", info.wifi.c_str());
  if (info.connected) {
    Serial.printf("IP         : %s\n", info.ip.c_str());
    Serial.printf("RSSI       : %d dBm\n", info.rssi);
  }
  Serial.printf("speed      : %s\n", info.speed.c_str());
  if (info.error) {
    Serial.println("error      : writing to Atom Motion failed (restart to clear)");
  }
  Serial.println("--------------");
}

}  // namespace status
