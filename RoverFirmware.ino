#include <Arduino.h>
#include <WiFi.h>
#include "include/BoardConfig.h"
#include "include/Defaults.h"
#include "src/SettingsStore.h"
#include "src/MotorControl.h"
#include "src/NetworkManager.h"
#include "src/CameraService.h"
#include "src/PortalServer.h"

void setup() {
  Serial.begin(115200);
  delay(250);
  Serial.printf("\nRover firmware %s\n", ROVER_VERSION);

  if (PIN_FACTORY_RESET >= 0) {
    pinMode(PIN_FACTORY_RESET, INPUT_PULLUP);
    const uint32_t startedAt = millis();
    while (digitalRead(PIN_FACTORY_RESET) == LOW &&
           millis() - startedAt < FACTORY_RESET_HOLD_MS) {
      delay(10);
    }
    if (digitalRead(PIN_FACTORY_RESET) == LOW) {
      Serial.println("Factory reset requested; clearing saved settings.");
      if (!SettingsStore::factoryReset()) {
        Serial.println("ERROR: could not clear saved settings.");
        for (;;) {
          delay(1000);
        }
      }
      delay(200);
      ESP.restart();
    }
  }

  // Start the radio before generating first-boot credentials so the ESP32 RNG
  // has its Wi-Fi entropy source available.
  WiFi.mode(WIFI_STA);
  delay(100);
  if (!SettingsStore::loadOrProvision()) {
    Serial.println("Settings storage unavailable; refusing to start network or motors.");
    for (;;) {
      delay(1000);
    }
  }
  MotorControl::begin();
  NetworkManager::begin();
  CameraService::begin();
  PortalServer::begin();
}

void loop() {
  NetworkManager::tick();
  PortalServer::tick();
  delay(2);
}
