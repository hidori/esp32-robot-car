#include "app.h"

#include <Arduino.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include <esp_mac.h>

#include "../board/board.h"
#include "../button/button.h"
#include "../drive/drive.h"
#include "../led/led.h"
#include "../settings/settings.h"
#include "../status/status.h"
#include "../web/web.h"
#include "../wifi_link/wifi_link.h"

namespace app {

namespace {

enum class Mode : uint8_t {
  Setup,
  Running,
};

// AP in setup mode
constexpr const char *kApPassword = "P@ssw0rd";
const IPAddress kApIp(192, 168, 4, 1);
const IPAddress kApSubnet(255, 255, 255, 0);

Mode g_mode = Mode::Setup;
bool g_error = false;
String g_ap_ssid;
String g_hostname;  // mDNS host name in running mode
bool g_mdns_started = false;

String formatMac(const uint8_t mac[6]) {
  char text[18];
  snprintf(text, sizeof(text), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(text);
}

String readMac(esp_mac_type_t type) {
  uint8_t mac[6] = {};
  esp_read_mac(mac, type);
  return formatMac(mac);
}

// "robot-car-XXXX" (XXXX: the last 4 hex digits of the station MAC address)
String makeApSsid() {
  uint8_t mac[6] = {};
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  char text[16];
  snprintf(text, sizeof(text), "robot-car-%02X%02X", mac[4], mac[5]);
  return String(text);
}

// Publish the host name and the web server by mDNS (running mode, after connecting)
void startMdns() {
  if (g_mdns_started) {
    return;
  }
  if (!MDNS.begin(g_hostname.c_str())) {
    Serial.println("mDNS failed to start");
    return;
  }
  MDNS.addService("http", "tcp", 80);
  g_mdns_started = true;
}

void stopMdns() {
  if (g_mdns_started) {
    MDNS.end();
    g_mdns_started = false;
  }
}

const char *modeName(Mode mode) {
  return mode == Mode::Setup ? "setup" : "running";
}

const char *wifiName() {
  if (g_mode == Mode::Setup) {
    return "not connected";
  }
  switch (wifi_link::state()) {
    case wifi_link::LinkState::Connecting:
      return "connecting";
    case wifi_link::LinkState::Connected:
      return "connected";
    case wifi_link::LinkState::Unavailable:
    default:
      return "unavailable";
  }
}

bool connected() {
  return g_mode == Mode::Running && wifi_link::state() == wifi_link::LinkState::Connected;
}

// Record an error when writing to the wheels failed (kept until restart)
bool checkDrive(bool ok) {
  if (!ok && !g_error) {
    g_error = true;
    Serial.println("Error: writing to Atom Motion failed");
  }
  return ok;
}

void printStatus() {
  status::Info info;
  info.mode = modeName(g_mode);
  info.sta_mac = readMac(ESP_MAC_WIFI_STA);
  info.ap_mac = readMac(ESP_MAC_WIFI_SOFTAP);
  info.ap_ssid = g_ap_ssid;
  info.ap_ip = g_mode == Mode::Setup ? kApIp.toString() : String();
  info.saved_ssid = settings::load().ssid;
  info.hostname = g_hostname;
  info.wifi = wifiName();
  info.connected = connected();
  info.ip = info.connected ? WiFi.localIP().toString() : String();
  info.rssi = info.connected ? WiFi.RSSI() : 0;
  info.speed = drive::toString(drive::speed());
  info.error = g_error;
  status::print(info);
}

String statusJson() {
  String json = "{\"ok\":true";
  json += ",\"mode\":\"";
  json += modeName(g_mode);
  json += "\",\"sta_mac\":\"";
  json += readMac(ESP_MAC_WIFI_STA);
  json += "\",\"hostname\":\"";
  json += g_hostname;
  json += "\",\"wifi\":\"";
  json += wifiName();
  json += "\",\"action\":\"";
  json += drive::toString(drive::action());
  json += "\",\"speed\":\"";
  json += drive::toString(drive::speed());
  json += "\"";
  if (connected()) {
    json += ",\"ip\":\"";
    json += WiFi.localIP().toString();
    json += "\",\"rssi\":";
    json += String(WiFi.RSSI());
  }
  json += ",\"error\":";
  json += g_error ? "true" : "false";
  json += "}";
  return json;
}

web::Callbacks makeCallbacks() {
  web::Callbacks callbacks;
  callbacks.status_json = statusJson;
  callbacks.set_action = [](drive::Action action) { return checkDrive(drive::setAction(action)); };
  callbacks.set_speed = [](drive::Speed speed) { return checkDrive(drive::setSpeed(speed)); };
  callbacks.load_settings = [](String *ssid, String *password) {
    const settings::WifiCredentials credentials = settings::load();
    *ssid = credentials.ssid;
    *password = credentials.password;
  };
  callbacks.save_settings = [](const String &ssid, const String &password) {
    const bool ok = settings::save({ssid, password});
    Serial.println(ok ? "Settings saved" : "Error: saving the settings failed");
    return ok;
  };
  return callbacks;
}

void enterSetup() {
  checkDrive(drive::setAction(drive::Action::Stop));
  web::end();
  stopMdns();
  wifi_link::end();
  WiFi.mode(WIFI_AP_STA);  // The station is used only to scan for APs
  WiFi.softAPConfig(kApIp, kApIp, kApSubnet);
  WiFi.softAP(g_ap_ssid.c_str(), kApPassword);
  g_mode = Mode::Setup;
  web::begin(web::Site::Setup, makeCallbacks());
}

// now_ms: the time used by the caller for the following wifi_link::update() calls
void enterRunning(uint32_t now_ms) {
  checkDrive(drive::setAction(drive::Action::Stop));
  web::end();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  const settings::WifiCredentials credentials = settings::load();
  g_mode = Mode::Running;
  wifi_link::begin(credentials.ssid, credentials.password, now_ms);
  web::begin(web::Site::Running, makeCallbacks());
}

void switchMode(uint32_t now_ms) {
  if (g_mode == Mode::Setup) {
    enterRunning(now_ms);
  } else {
    enterSetup();
  }
  Serial.printf("Mode changed to %s\n", modeName(g_mode));
  printStatus();
}

void handleWifiEvent(wifi_link::LinkEvent event) {
  switch (event) {
    case wifi_link::LinkEvent::Connected:
      startMdns();
      Serial.println("WiFi connected");
      printStatus();
      break;
    case wifi_link::LinkEvent::ConnectFailed:
      Serial.printf("WiFi connection failed; retrying in %lu s\n",
                    static_cast<unsigned long>(wifi_link::LinkMachine::kRetryDelayMs / 1000));
      break;
    case wifi_link::LinkEvent::Disconnected:
      checkDrive(drive::setAction(drive::Action::Stop));
      stopMdns();
      Serial.println("WiFi disconnected; stopped");
      break;
    case wifi_link::LinkEvent::None:
    default:
      break;
  }
}

led::Indication indication() {
  if (g_error) {
    return led::Indication::Error;
  }
  if (g_mode == Mode::Setup) {
    return led::Indication::Setup;
  }
  switch (wifi_link::state()) {
    case wifi_link::LinkState::Connecting:
      return led::Indication::Connecting;
    case wifi_link::LinkState::Connected:
      return led::Indication::Connected;
    case wifi_link::LinkState::Unavailable:
    default:
      return led::Indication::WifiUnavailable;
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  led::begin(board::kRgbLedPin);
  button::begin(board::kButtonPin, board::kButtonActiveLow);
  checkDrive(drive::begin());
  g_ap_ssid = makeApSsid();
  g_hostname = g_ap_ssid;
  g_hostname.toLowerCase();

  Serial.println();
  Serial.println("Robot Car started");
  if (settings::load().ssid.isEmpty()) {
    enterSetup();
  } else {
    enterRunning(millis());
  }
  printStatus();
}

void loop() {
  const uint32_t now = millis();

  switch (button::poll(now)) {
    case button::Press::Short:
      printStatus();
      break;
    case button::Press::Long:
      switchMode(now);
      break;
    case button::Press::None:
    default:
      break;
  }

  if (g_mode == Mode::Running) {
    handleWifiEvent(wifi_link::update(now));
  }

  web::handle();
  led::show(indication(), now);
}

}  // namespace app
