#include "PortalServer.h"

#include <Arduino.h>
#include <WebServer.h>
#include <Update.h>
#include <WiFi.h>
#include <cmath>
#include <cstdlib>
#include "CameraService.h"
#include "../include/Defaults.h"
#include "../include/SettingsValidation.h"
#include "MotorControl.h"
#include "NetworkManager.h"
#include "PortalPage.h"
#include "SettingsStore.h"
#include "SettingsJson.h"

namespace {
WebServer server(80);
bool updateAuthorized = false;
bool updateStarted = false;
bool updateSucceeded = false;
String updateFailure;

bool authorized() {
  if (server.authenticate("admin", SettingsStore::settings.adminPassword.c_str())) {
    return true;
  }
  server.requestAuthentication(BASIC_AUTH, "Rover admin", "Administrator login required");
  return false;
}

bool hasAdminCredentials() {
  return server.authenticate("admin", SettingsStore::settings.adminPassword.c_str());
}

bool sameOriginOrNativeClient() {
  if (!server.hasHeader("Origin")) {
    return true;
  }
  return server.header("Origin") == String("http://") + server.header("Host");
}

bool parseFloatArg(const char *name, float &value) {
  if (!server.hasArg(name)) {
    return false;
  }
  const String text = server.arg(name);
  char *end = nullptr;
  value = strtof(text.c_str(), &end);
  return end != text.c_str() && *end == '\0' && std::isfinite(value);
}

bool parseIntArg(const char *name, int minimum, int maximum, int &value) {
  if (!server.hasArg(name)) {
    return false;
  }
  const String text = server.arg(name);
  char *end = nullptr;
  const long parsed = strtol(text.c_str(), &end, 10);
  if (end == text.c_str() || *end != '\0' || parsed < minimum || parsed > maximum) {
    return false;
  }
  value = static_cast<int>(parsed);
  return true;
}

bool parseTrimArg(const char *name, uint8_t &value) {
  return server.hasArg(name) &&
         SettingsValidation::parseTrimPercent(server.arg(name).c_str(), value);
}

void sendJson(int code, const String &body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", body);
}

void sendPortalRedirect() {
  server.sendHeader("Location", "/");
  server.sendHeader("Cache-Control", "no-store");
  server.send(302, "text/plain", "Open http://192.168.4.1/ to control the rover.");
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", PORTAL_PAGE);
}

void handleStatus() {
  String json = "{\"version\":\"";
  json += ROVER_VERSION;
  json += "\",\"motorReady\":";
  json += MotorControl::available() ? "true" : "false";
  json += ",\"cameraReady\":";
  json += CameraService::available() ? "true" : "false";
  json += ",\"maxSpeed\":";
  json += SettingsStore::settings.maxSpeedPercent;
  json += ",\"staConnected\":";
  json += WiFi.status() == WL_CONNECTED ? "true" : "false";
  json += ",\"staIp\":\"";
  json += WiFi.localIP().toString();
  json += "\"";
  json += ",\"apIp\":\"";
  json += WiFi.softAPIP().toString();
  json += "\"}";
  sendJson(200, json);
}

void handleDrive() {
  if (!sameOriginOrNativeClient()) {
    sendJson(403, "{\"error\":\"cross-origin request refused\"}");
    return;
  }
  if (!authorized()) {
    return;
  }
  float x = 0.0f;
  float y = 0.0f;
  if (!parseFloatArg("x", x) || !parseFloatArg("y", y) ||
      std::fabs(x) > 1.0f || std::fabs(y) > 1.0f) {
    sendJson(400, "{\"error\":\"x and y must be finite values from -1 to 1\"}");
    return;
  }
  MotorControl::command(x, y);
  String response = "{\"accepted\":true,\"motorReady\":";
  response += MotorControl::available() ? "true" : "false";
  response += "}";
  sendJson(200, response);
}

void handleStop() {
  if (!sameOriginOrNativeClient()) {
    sendJson(403, "{\"error\":\"cross-origin request refused\"}");
    return;
  }
  if (!authorized()) {
    return;
  }
  MotorControl::stop();
  sendJson(200, "{\"stopped\":true}");
}

void handleGetSettings() {
  if (!authorized()) {
    return;
  }
  sendJson(200, SettingsJson::serialize(SettingsStore::settings));
}

void handleSaveSettings() {
  if (!sameOriginOrNativeClient()) {
    sendJson(403, "{\"error\":\"cross-origin request refused\"}");
    return;
  }
  if (!authorized()) {
    return;
  }
  RoverSettings candidate = SettingsStore::settings;
  int value = 0;
  if (!server.hasArg("apSsid") || server.arg("apSsid").isEmpty() ||
      server.arg("apSsid").length() > 32 ||
      !parseIntArg("maxSpeed", 1, 70, value)) {
    sendJson(400, "{\"error\":\"invalid SSID or maxSpeed\"}");
    return;
  }
  candidate.apSsid = server.arg("apSsid");
  candidate.maxSpeedPercent = value;
  if (!parseIntArg("commandTimeoutMs", 200, 1500, value)) {
    sendJson(400, "{\"error\":\"commandTimeoutMs must be 200 to 1500\"}");
    return;
  }
  candidate.commandTimeoutMs = value;
  if (!parseIntArg("rampPercentPerTick", 1, 20, value)) {
    sendJson(400, "{\"error\":\"rampPercentPerTick must be 1 to 20\"}");
    return;
  }
  candidate.rampPercentPerTick = value;
  uint8_t leftTrimPercent = 0;
  if (!parseTrimArg("leftTrimPercent", leftTrimPercent)) {
    sendJson(400, "{\"error\":\"leftTrimPercent must be an integer from 50 to 150\"}");
    return;
  }
  candidate.leftTrimPercent = leftTrimPercent;
  uint8_t rightTrimPercent = 0;
  if (!parseTrimArg("rightTrimPercent", rightTrimPercent)) {
    sendJson(400, "{\"error\":\"rightTrimPercent must be an integer from 50 to 150\"}");
    return;
  }
  candidate.rightTrimPercent = rightTrimPercent;
  if (!parseIntArg("cameraQuality", 10, 30, value)) {
    sendJson(400, "{\"error\":\"cameraQuality must be 10 to 30\"}");
    return;
  }
  candidate.cameraQuality = value;
  if (!parseIntArg("cameraSize", 0, 2, value)) {
    sendJson(400, "{\"error\":\"cameraSize must be 0 to 2\"}");
    return;
  }
  candidate.cameraSize = value;
  if (server.hasArg("apPassword") && !server.arg("apPassword").isEmpty()) {
    if (server.arg("apPassword").length() < 8 || server.arg("apPassword").length() > 63) {
      sendJson(400, "{\"error\":\"AP password must be 8 to 63 characters\"}");
      return;
    }
    candidate.apPassword = server.arg("apPassword");
  }
  if (server.hasArg("adminPassword") && !server.arg("adminPassword").isEmpty()) {
    if (server.arg("adminPassword").length() < 12) {
      sendJson(400, "{\"error\":\"admin password must be at least 12 characters\"}");
      return;
    }
    candidate.adminPassword = server.arg("adminPassword");
  }
  if (server.hasArg("clearHome") && server.arg("clearHome") == "1") {
    candidate.homeSsid = "";
    candidate.homePassword = "";
  } else {
    if (server.hasArg("homeSsid")) {
      candidate.homeSsid = server.arg("homeSsid");
    }
    if (server.hasArg("homePassword") && !server.arg("homePassword").isEmpty()) {
      candidate.homePassword = server.arg("homePassword");
    } else if (server.hasArg("openHome") && server.arg("openHome") == "1") {
      candidate.homePassword = "";
    } else if (candidate.homeSsid.isEmpty()) {
      candidate.homePassword = "";
    } else if (candidate.homeSsid != SettingsStore::settings.homeSsid) {
      sendJson(400, "{\"error\":\"enter the new home Wi-Fi password or select open network\"}");
      return;
    }
  }
  if (candidate.homeSsid.length() > 32 ||
      !SettingsValidation::validHomeWifiPassword(candidate.homePassword)) {
    sendJson(400, "{\"error\":\"home Wi-Fi SSID must be at most 32 characters and password must be blank or 8 to 63 characters\"}");
    return;
  }
  candidate.invertLeft = server.hasArg("invertLeft") && server.arg("invertLeft") == "1";
  candidate.invertRight = server.hasArg("invertRight") && server.arg("invertRight") == "1";

  const RoverSettings previous = SettingsStore::settings;
  MotorControl::stop();
  SettingsStore::settings = candidate;
  if (!SettingsStore::save()) {
    SettingsStore::settings = previous;
    sendJson(500, "{\"error\":\"settings could not be saved\"}");
    return;
  }
  MotorControl::refreshSettings();
  sendJson(200, "{\"saved\":true,\"restarting\":true}");
  delay(300);
  ESP.restart();
}

void handleFactoryReset() {
  if (!sameOriginOrNativeClient()) {
    server.send(403, "text/plain", "Cross-origin request refused.");
    return;
  }
  if (!authorized()) {
    return;
  }
  MotorControl::stop();
  if (!SettingsStore::factoryReset()) {
    server.send(500, "text/plain", "Could not clear saved settings.");
    return;
  }
  server.send(200, "text/plain", "Settings cleared. Rebooting; new credentials will be printed to Serial.");
  delay(300);
  ESP.restart();
}

void handleUpdateUpload() {
  HTTPUpload &upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    updateAuthorized = sameOriginOrNativeClient() && hasAdminCredentials();
    updateStarted = false;
    updateSucceeded = false;
    updateFailure = "";
    MotorControl::stop();
    if (!updateAuthorized) {
      updateFailure = "administrator authentication required";
    } else if (!upload.filename.endsWith(".bin")) {
      updateFailure = "select a compiled .bin firmware file";
    } else if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
      updateFailure = "OTA partition unavailable or update could not start";
    } else {
      updateStarted = true;
    }
  } else if (upload.status == UPLOAD_FILE_WRITE && updateStarted) {
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
      updateFailure = "firmware write failed";
      Update.abort();
      updateStarted = false;
    }
  } else if (upload.status == UPLOAD_FILE_END && updateStarted) {
    updateSucceeded = Update.end(true);
    updateStarted = false;
    if (!updateSucceeded) {
      updateFailure = "firmware image rejected or OTA write incomplete";
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED && updateStarted) {
    Update.abort();
    updateStarted = false;
    updateFailure = "upload was cancelled";
  }
}

void handleUpdateComplete() {
  if (!sameOriginOrNativeClient()) {
    server.send(403, "text/plain", "Cross-origin request refused.");
    return;
  }
  if (!updateAuthorized) {
    server.requestAuthentication(BASIC_AUTH, "Rover admin", "Administrator login required");
    return;
  }
  if (!updateSucceeded) {
    server.send(400, "text/plain", updateFailure.isEmpty()
                    ? "Firmware update failed." : updateFailure);
    return;
  }
  server.send(200, "text/plain", "Firmware written. Rebooting.");
  delay(500);
  ESP.restart();
}

void handleNotFound() {
  sendPortalRedirect();
}
}

namespace PortalServer {
void begin() {
  const char *headers[] = {"Origin", "Host", "Authorization"};
  server.collectHeaders(headers, sizeof(headers) / sizeof(headers[0]));
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/drive", HTTP_POST, handleDrive);
  server.on("/api/stop", HTTP_POST, handleStop);
  server.on("/api/settings", HTTP_GET, handleGetSettings);
  server.on("/api/settings", HTTP_POST, handleSaveSettings);
  server.on("/api/factory-reset", HTTP_POST, handleFactoryReset);
  server.on("/update", HTTP_POST, handleUpdateComplete, handleUpdateUpload);
  server.onNotFound(handleNotFound);
  server.setTimeout(1000);
  server.begin();
  Serial.println("Captive portal HTTP server ready on port 80.");
}

void tick() {
  server.handleClient();
}
}
