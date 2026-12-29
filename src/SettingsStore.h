#pragma once

#include <Arduino.h>

struct RoverSettings {
  String apSsid;
  String apPassword;
  String adminPassword;
  String homeSsid;
  String homePassword;
  uint8_t maxSpeedPercent;
  uint16_t commandTimeoutMs;
  uint8_t rampPercentPerTick;
  uint8_t leftTrimPercent;
  uint8_t rightTrimPercent;
  bool invertLeft;
  bool invertRight;
  uint8_t cameraQuality;
  uint8_t cameraSize;
};

namespace SettingsStore {
extern RoverSettings settings;

bool loadOrProvision();
bool save();
bool factoryReset();
}
