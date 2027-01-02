#include "SettingsStore.h"

#include <Preferences.h>
#include <esp_system.h>
#include "../include/Defaults.h"
#include "../include/SettingsValidation.h"

namespace {
constexpr char kNamespace[] = "rover";
constexpr char kAlphabet[] = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789";

String randomPassword(size_t length) {
  String value;
  value.reserve(length);
  for (size_t i = 0; i < length; ++i) {
    value += kAlphabet[esp_random() % (sizeof(kAlphabet) - 1)];
  }
  return value;
}

void setDefaults(RoverSettings &settings) {
  const uint64_t mac = ESP.getEfuseMac();
  char ssid[24];
  snprintf(ssid, sizeof(ssid), "Rover-%04X", static_cast<unsigned>((mac >> 16) & 0xFFFF));
  settings.apSsid = ssid;
  settings.apPassword = randomPassword(14);
  settings.adminPassword = randomPassword(18);
  settings.homeSsid = "";
  settings.homePassword = "";
  settings.maxSpeedPercent = DEFAULT_MAX_SPEED_PERCENT;
  settings.commandTimeoutMs = DEFAULT_COMMAND_TIMEOUT_MS;
  settings.rampPercentPerTick = DEFAULT_RAMP_PERCENT_PER_TICK;
  settings.leftTrimPercent = DEFAULT_LEFT_TRIM_PERCENT;
  settings.rightTrimPercent = DEFAULT_RIGHT_TRIM_PERCENT;
  settings.invertLeft = false;
  settings.invertRight = false;
  settings.cameraQuality = DEFAULT_CAMERA_QUALITY;
  settings.cameraSize = DEFAULT_CAMERA_SIZE;
}

void load(Preferences &prefs, RoverSettings &settings) {
  settings.apSsid = prefs.getString("apSsid", settings.apSsid);
  settings.apPassword = prefs.getString("apPass", settings.apPassword);
  settings.adminPassword = prefs.getString("adminPass", settings.adminPassword);
  settings.homeSsid = prefs.getString("homeSsid", "");
  settings.homePassword = prefs.getString("homePass", "");
  settings.maxSpeedPercent = prefs.getUChar("maxSpeed", DEFAULT_MAX_SPEED_PERCENT);
  settings.commandTimeoutMs = prefs.getUShort("cmdTimeout", DEFAULT_COMMAND_TIMEOUT_MS);
  settings.rampPercentPerTick = prefs.getUChar("ramp", DEFAULT_RAMP_PERCENT_PER_TICK);
  settings.leftTrimPercent = prefs.getUChar("leftTrim", DEFAULT_LEFT_TRIM_PERCENT);
  settings.rightTrimPercent = prefs.getUChar("rightTrim", DEFAULT_RIGHT_TRIM_PERCENT);
  settings.invertLeft = prefs.getBool("invertLeft", false);
  settings.invertRight = prefs.getBool("invertRight", false);
  settings.cameraQuality = prefs.getUChar("camQuality", DEFAULT_CAMERA_QUALITY);
  settings.cameraSize = prefs.getUChar("camSize", DEFAULT_CAMERA_SIZE);

  settings.maxSpeedPercent = constrain(settings.maxSpeedPercent, 1, MAX_ALLOWED_SPEED_PERCENT);
  settings.commandTimeoutMs = constrain(settings.commandTimeoutMs,
                                        MIN_COMMAND_TIMEOUT_MS, MAX_COMMAND_TIMEOUT_MS);
  settings.rampPercentPerTick = constrain(settings.rampPercentPerTick, 1, 20);
  settings.leftTrimPercent = constrain(settings.leftTrimPercent, 50, 150);
  settings.rightTrimPercent = constrain(settings.rightTrimPercent, 50, 150);
  settings.cameraQuality = constrain(settings.cameraQuality, 10, 30);
  settings.cameraSize = constrain(settings.cameraSize, 0, 2);
}
}

namespace SettingsStore {
RoverSettings settings;

bool loadOrProvision() {
  Preferences prefs;
  if (!prefs.begin(kNamespace, false)) {
    Serial.println("ERROR: unable to open settings storage.");
    return false;
  }
  const bool alreadyProvisioned = prefs.getBool("initialized", false);
  if (alreadyProvisioned) {
    const bool requiredKeysExist = prefs.isKey("apSsid") && prefs.isKey("apPass") &&
                                   prefs.isKey("adminPass");
    setDefaults(settings);
    load(prefs, settings);
    prefs.end();
    if (!requiredKeysExist || settings.apSsid.isEmpty() || settings.apSsid.length() > 32 ||
        settings.apPassword.length() < 8 || settings.apPassword.length() > 63 ||
        settings.adminPassword.length() < 12 || settings.adminPassword.length() > 64 ||
        settings.homeSsid.length() > 32 ||
        !SettingsValidation::validHomeWifiPassword(settings.homePassword)) {
      Serial.println("ERROR: saved Wi-Fi/admin credentials are invalid; refusing startup.");
      return false;
    }
    return true;
  }

  setDefaults(settings);
  const bool stored =
      prefs.putString("apSsid", settings.apSsid) > 0 &&
      prefs.putString("apPass", settings.apPassword) > 0 &&
      prefs.putString("adminPass", settings.adminPassword) > 0 &&
      prefs.putUChar("maxSpeed", settings.maxSpeedPercent) > 0 &&
      prefs.putUShort("cmdTimeout", settings.commandTimeoutMs) > 0 &&
      prefs.putUChar("ramp", settings.rampPercentPerTick) > 0 &&
      prefs.putUChar("leftTrim", settings.leftTrimPercent) > 0 &&
      prefs.putUChar("rightTrim", settings.rightTrimPercent) > 0 &&
      prefs.putBool("invertLeft", settings.invertLeft) > 0 &&
      prefs.putBool("invertRight", settings.invertRight) > 0 &&
      prefs.putUChar("camQuality", settings.cameraQuality) > 0 &&
      prefs.putUChar("camSize", settings.cameraSize) > 0 &&
      prefs.putBool("initialized", true) > 0;
  prefs.end();
  if (!stored) {
    Serial.println("ERROR: failed to persist first-boot settings.");
    return false;
  }

  Serial.println("First-boot credentials (record these; passwords are not shown in the portal):");
  Serial.printf("  AP SSID: %s\n  AP password: %s\n", settings.apSsid.c_str(),
                settings.apPassword.c_str());
  Serial.printf("  Admin username: admin\n  Admin password: %s\n",
                settings.adminPassword.c_str());
  return true;
}

bool save() {
  if (settings.apSsid.isEmpty() || settings.apSsid.length() > 32 ||
      settings.apPassword.length() < 8 || settings.apPassword.length() > 63 ||
      settings.adminPassword.length() < 12 || settings.adminPassword.length() > 64 ||
      settings.homeSsid.length() > 32 ||
      !SettingsValidation::validHomeWifiPassword(settings.homePassword)) {
    return false;
  }
  settings.maxSpeedPercent = constrain(settings.maxSpeedPercent, 1, MAX_ALLOWED_SPEED_PERCENT);
  settings.commandTimeoutMs = constrain(settings.commandTimeoutMs,
                                        MIN_COMMAND_TIMEOUT_MS, MAX_COMMAND_TIMEOUT_MS);
  settings.rampPercentPerTick = constrain(settings.rampPercentPerTick, 1, 20);
  settings.leftTrimPercent = constrain(settings.leftTrimPercent, 50, 150);
  settings.rightTrimPercent = constrain(settings.rightTrimPercent, 50, 150);
  settings.cameraQuality = constrain(settings.cameraQuality, 10, 30);
  settings.cameraSize = constrain(settings.cameraSize, 0, 2);

  Preferences prefs;
  if (!prefs.begin(kNamespace, false)) {
    return false;
  }
  bool stored =
      prefs.putString("apSsid", settings.apSsid) > 0 &&
      prefs.putString("apPass", settings.apPassword) > 0 &&
      prefs.putString("adminPass", settings.adminPassword) > 0 &&
      prefs.putUChar("maxSpeed", settings.maxSpeedPercent) > 0 &&
      prefs.putUShort("cmdTimeout", settings.commandTimeoutMs) > 0 &&
      prefs.putUChar("ramp", settings.rampPercentPerTick) > 0 &&
      prefs.putUChar("leftTrim", settings.leftTrimPercent) > 0 &&
      prefs.putUChar("rightTrim", settings.rightTrimPercent) > 0 &&
      prefs.putBool("invertLeft", settings.invertLeft) > 0 &&
      prefs.putBool("invertRight", settings.invertRight) > 0 &&
      prefs.putUChar("camQuality", settings.cameraQuality) > 0 &&
      prefs.putUChar("camSize", settings.cameraSize) > 0 &&
      prefs.putBool("initialized", true) > 0;
  prefs.putString("homeSsid", settings.homeSsid);
  prefs.putString("homePass", settings.homePassword);
  stored = stored &&
           prefs.getString("apSsid", "") == settings.apSsid &&
           prefs.getString("apPass", "") == settings.apPassword &&
           prefs.getString("adminPass", "") == settings.adminPassword &&
           prefs.getString("homeSsid", "") == settings.homeSsid &&
           prefs.getString("homePass", "") == settings.homePassword &&
           prefs.getUChar("maxSpeed", 0) == settings.maxSpeedPercent &&
           prefs.getUShort("cmdTimeout", 0) == settings.commandTimeoutMs &&
           prefs.getUChar("ramp", 0) == settings.rampPercentPerTick &&
           prefs.getUChar("leftTrim", 0) == settings.leftTrimPercent &&
           prefs.getUChar("rightTrim", 0) == settings.rightTrimPercent &&
           prefs.getBool("invertLeft", !settings.invertLeft) == settings.invertLeft &&
           prefs.getBool("invertRight", !settings.invertRight) == settings.invertRight &&
           prefs.getUChar("camQuality", 0) == settings.cameraQuality &&
           prefs.getUChar("camSize", 255) == settings.cameraSize;
  prefs.end();
  return stored;
}

bool factoryReset() {
  Preferences prefs;
  if (prefs.begin(kNamespace, false)) {
    const bool cleared = prefs.clear();
    prefs.end();
    return cleared;
  }
  return false;
}
}
