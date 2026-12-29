#include "../src/SettingsJson.h"
#include "../src/SettingsStore.h"

#include <Preferences.h>
#include <cassert>

int main() {
  assert(SettingsStore::loadOrProvision());
  SettingsStore::settings.leftTrimPercent = 73;
  SettingsStore::settings.rightTrimPercent = 141;
  assert(SettingsStore::save());

  SettingsStore::settings.leftTrimPercent = 100;
  SettingsStore::settings.rightTrimPercent = 100;
  assert(SettingsStore::loadOrProvision());
  assert(SettingsStore::settings.leftTrimPercent == 73);
  assert(SettingsStore::settings.rightTrimPercent == 141);

  const String response = SettingsJson::serialize(SettingsStore::settings);
  assert(response == "{\"apSsid\":\"Rover-5678\",\"maxSpeed\":35,"
                     "\"commandTimeoutMs\":400,\"rampPercentPerTick\":3,"
                     "\"leftTrimPercent\":73,\"rightTrimPercent\":141,"
                     "\"cameraQuality\":18,\"cameraSize\":0,\"homeSsid\":\"\","
                     "\"invertLeft\":false,\"invertRight\":false}");
  SettingsStore::settings.apSsid = "Rover\"test";
  SettingsStore::settings.homeSsid = "Home\\test";
  const String escaped = SettingsJson::serialize(SettingsStore::settings);
  assert(escaped == "{\"apSsid\":\"Rover\\\"test\",\"maxSpeed\":35,"
                    "\"commandTimeoutMs\":400,\"rampPercentPerTick\":3,"
                    "\"leftTrimPercent\":73,\"rightTrimPercent\":141,"
                    "\"cameraQuality\":18,\"cameraSize\":0,"
                    "\"homeSsid\":\"Home\\\\test\","
                    "\"invertLeft\":false,\"invertRight\":false}");
  return 0;
}
