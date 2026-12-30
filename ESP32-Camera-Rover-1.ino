#include <Arduino.h>
#include <WiFi.h>
#include "include/BoardConfig.h"
#include "include/Defaults.h"
#include "include/PinValidation.h"
#include "src/SettingsStore.h"
#include "src/MotorControl.h"
#include "src/NetworkManager.h"
#include "src/CameraService.h"
#include "src/PortalServer.h"

void setup() {
  Serial.begin(115200);
  delay(250);
  Serial.printf("\nRover firmware %s\n", ROVER_VERSION);

  const int motorPins[] = {PIN_MOTOR_ENA, PIN_MOTOR_IN1, PIN_MOTOR_IN2,
                           PIN_MOTOR_IN3, PIN_MOTOR_IN4, PIN_MOTOR_ENB};
  const int requiredCameraPins[] = {
      PIN_CAM_XCLK, PIN_CAM_SIOD, PIN_CAM_SIOC, PIN_CAM_D0, PIN_CAM_D1,
      PIN_CAM_D2, PIN_CAM_D3, PIN_CAM_D4, PIN_CAM_D5, PIN_CAM_D6, PIN_CAM_D7,
      PIN_CAM_VSYNC, PIN_CAM_HREF, PIN_CAM_PCLK};
  const int optionalCameraPins[] = {PIN_CAM_PWDN, PIN_CAM_RESET};
  const bool resetPinValid = PinValidation::factoryResetPinValid(
      PIN_FACTORY_RESET, motorPins, sizeof(motorPins) / sizeof(motorPins[0]),
      requiredCameraPins, sizeof(requiredCameraPins) / sizeof(requiredCameraPins[0]),
      optionalCameraPins, sizeof(optionalCameraPins) / sizeof(optionalCameraPins[0]));
  if (PIN_FACTORY_RESET >= 0 && !resetPinValid) {
    Serial.println("Factory reset button disabled: its GPIO is invalid or conflicts with another function.");
  }
  if (PIN_FACTORY_RESET >= 0 && resetPinValid) {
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
