#include "web.h"

#include <WebServer.h>
#include <WiFi.h>

#include "json.h"
#include "pages.h"

namespace web {

namespace {

constexpr uint16_t kPort = 80;

// Length limits of the WiFi settings
constexpr size_t kMaxSsidBytes = 32;
constexpr size_t kMinPasswordLength = 8;
constexpr size_t kMaxPasswordLength = 63;

WebServer g_server(kPort);
Site g_site = Site::Setup;
Callbacks g_callbacks;
bool g_routes_ready = false;
bool g_running = false;

void sendJson(int code, const String &json) {
  g_server.send(code, "application/json", json);
}

void sendError(int code, const char *reason) {
  sendJson(code, String("{\"ok\":false,\"error\":") + quoteJson(reason).c_str() + "}");
}

void sendNotFound() {
  sendError(404, "not found");
}

// Returns true if the request is for the current site; otherwise answers 404
bool onSite(Site site) {
  if (g_site != site) {
    sendNotFound();
    return false;
  }
  return true;
}

void handleRoot() {
  const char *page = g_site == Site::Setup ? kSetupPage : kControlPage;
  g_server.send(200, "text/html; charset=utf-8", page);
}

void handleScan() {
  if (!onSite(Site::Setup)) {
    return;
  }
  const int count = WiFi.scanNetworks();
  if (count < 0) {
    sendError(500, "scan failed");
    return;
  }
  String json = "{\"ok\":true,\"networks\":[";
  bool first = true;
  for (int i = 0; i < count; ++i) {
    const String ssid = WiFi.SSID(i);
    if (ssid.isEmpty()) {
      continue;  // Hidden network
    }
    if (!first) {
      json += ",";
    }
    first = false;
    json += "{\"ssid\":";
    json += quoteJson(ssid.c_str()).c_str();
    json += ",\"rssi\":";
    json += String(WiFi.RSSI(i));
    json += "}";
  }
  json += "]}";
  WiFi.scanDelete();
  sendJson(200, json);
}

void handleConfigGet() {
  if (!onSite(Site::Setup)) {
    return;
  }
  String ssid;
  String password;
  g_callbacks.load_settings(&ssid, &password);
  String json = "{\"ok\":true,\"ssid\":";
  json += quoteJson(ssid.c_str()).c_str();
  json += ",\"password\":";
  json += quoteJson(password.c_str()).c_str();
  json += "}";
  sendJson(200, json);
}

void handleConfig() {
  if (!onSite(Site::Setup)) {
    return;
  }
  const String ssid = g_server.arg("ssid");
  const String password = g_server.arg("password");
  if (ssid.isEmpty() || ssid.length() > kMaxSsidBytes) {
    sendError(400, "ssid must be 1-32 bytes");
    return;
  }
  if (!password.isEmpty() && (password.length() < kMinPasswordLength || password.length() > kMaxPasswordLength)) {
    sendError(400, "password must be empty or 8-63 characters");
    return;
  }
  if (!g_callbacks.save_settings(ssid, password)) {
    sendError(500, "saving failed");
    return;
  }
  sendJson(200, "{\"ok\":true}");
}

// Available in both modes
void handleStatus() {
  sendJson(200, g_callbacks.status_json());
}

void handleDrive() {
  if (!onSite(Site::Running)) {
    return;
  }
  drive::Action action;
  if (!drive::parseAction(g_server.arg("action").c_str(), &action)) {
    sendError(400, "action must be forward, backward, right, left or stop");
    return;
  }
  if (!g_callbacks.set_action(action)) {
    sendError(500, "writing to the wheels failed");
    return;
  }
  sendJson(200, g_callbacks.status_json());
}

void handleSpeed() {
  if (!onSite(Site::Running)) {
    return;
  }
  drive::Speed speed;
  if (!drive::parseSpeed(g_server.arg("value").c_str(), &speed)) {
    sendError(400, "value must be low, medium or high");
    return;
  }
  if (!g_callbacks.set_speed(speed)) {
    sendError(500, "writing to the wheels failed");
    return;
  }
  sendJson(200, g_callbacks.status_json());
}

void setupRoutes() {
  g_server.on("/", HTTP_GET, handleRoot);
  g_server.on("/api/scan", HTTP_GET, handleScan);
  g_server.on("/api/config", HTTP_GET, handleConfigGet);
  g_server.on("/api/config", HTTP_POST, handleConfig);
  g_server.on("/api/status", HTTP_GET, handleStatus);
  g_server.on("/api/drive", HTTP_POST, handleDrive);
  g_server.on("/api/speed", HTTP_POST, handleSpeed);
  g_server.onNotFound(sendNotFound);
}

}  // namespace

void begin(Site site, const Callbacks &callbacks) {
  g_site = site;
  g_callbacks = callbacks;
  if (!g_routes_ready) {
    setupRoutes();
    g_routes_ready = true;
  }
  g_server.begin();
  g_running = true;
}

void end() {
  if (g_running) {
    g_server.stop();
    g_running = false;
  }
}

void handle() {
  if (g_running) {
    g_server.handleClient();
  }
}

}  // namespace web
