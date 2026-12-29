#pragma once

#include <Arduino.h>
#include "SettingsStore.h"

namespace SettingsJson {

inline String escape(const String &value) {
  String escaped;
  escaped.reserve(value.length() + 8);
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value[i];
    if (c == '"' || c == '\\') {
      escaped += '\\';
      escaped += c;
    } else if (static_cast<uint8_t>(c) >= 0x20) {
      escaped += c;
    }
  }
  return escaped;
}

inline String serialize(const RoverSettings &settings) {
  String json = "{\"apSsid\":\"";
  json += escape(settings.apSsid);
  json += "\",\"maxSpeed\":";
  json += settings.maxSpeedPercent;
  json += ",\"commandTimeoutMs\":";
  json += settings.commandTimeoutMs;
  json += ",\"rampPercentPerTick\":";
  json += settings.rampPercentPerTick;
  json += ",\"leftTrimPercent\":";
  json += settings.leftTrimPercent;
  json += ",\"rightTrimPercent\":";
  json += settings.rightTrimPercent;
  json += ",\"cameraQuality\":";
  json += settings.cameraQuality;
  json += ",\"cameraSize\":";
  json += settings.cameraSize;
  json += ",\"homeSsid\":\"";
  json += escape(settings.homeSsid);
  json += "\",\"invertLeft\":";
  json += settings.invertLeft ? "true" : "false";
  json += ",\"invertRight\":";
  json += settings.invertRight ? "true" : "false";
  json += "}";
  return json;
}

}  // namespace SettingsJson
