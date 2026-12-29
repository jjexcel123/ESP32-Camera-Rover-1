#include "MotorControl.h"

#include <Arduino.h>
#include <driver/ledc.h>
#include <freertos/FreeRTOS.h>
#include "../include/BoardConfig.h"
#include "../include/ControlMath.h"
#include "../include/PinValidation.h"
#include "SettingsStore.h"

namespace {
constexpr uint32_t kPwmFrequency = 18000;
constexpr ledc_timer_bit_t kPwmResolution = LEDC_TIMER_8_BIT;
constexpr ledc_timer_t kPwmTimer = LEDC_TIMER_1;
constexpr ledc_channel_t kLeftPwmChannel = LEDC_CHANNEL_2;
constexpr ledc_channel_t kRightPwmChannel = LEDC_CHANNEL_3;
constexpr int kPwmMaximum = (1 << kPwmResolution) - 1;

volatile bool driverReady = false;
float targetLeft = 0.0f;
float targetRight = 0.0f;
float currentLeft = 0.0f;
float currentRight = 0.0f;
uint32_t lastCommandAt = 0;
uint32_t lastRampAt = 0;
bool stopPending = false;
portMUX_TYPE motorMux = portMUX_INITIALIZER_UNLOCKED;

struct DriveSettings {
  uint8_t maxSpeedPercent;
  uint16_t commandTimeoutMs;
  uint8_t rampPercentPerTick;
  uint8_t leftTrimPercent;
  uint8_t rightTrimPercent;
  bool invertLeft;
  bool invertRight;
};
DriveSettings driveSettings = {};

bool motorPinsValid() {
  const int pins[] = {PIN_MOTOR_ENA, PIN_MOTOR_IN1, PIN_MOTOR_IN2,
                      PIN_MOTOR_IN3, PIN_MOTOR_IN4, PIN_MOTOR_ENB};
  const int cameraPins[] = {PIN_CAM_PWDN, PIN_CAM_RESET, PIN_CAM_XCLK,
                            PIN_CAM_SIOD, PIN_CAM_SIOC, PIN_CAM_D0, PIN_CAM_D1,
                            PIN_CAM_D2, PIN_CAM_D3, PIN_CAM_D4, PIN_CAM_D5,
                            PIN_CAM_D6, PIN_CAM_D7, PIN_CAM_VSYNC, PIN_CAM_HREF,
                            PIN_CAM_PCLK};
  return PinValidation::motorPinsValid(
      pins, sizeof(pins) / sizeof(pins[0]), cameraPins,
      sizeof(cameraPins) / sizeof(cameraPins[0]));
}

bool applyMotor(ledc_channel_t channel, int firstPin, int secondPin, float value) {
  value = ControlMath::clampUnit(value);
  const int duty = static_cast<int>(std::lround(std::fabs(value) * kPwmMaximum));
  if (duty == 0) {
    digitalWrite(firstPin, LOW);
    digitalWrite(secondPin, LOW);
    return ledc_set_duty(LEDC_LOW_SPEED_MODE, channel, 0) == ESP_OK &&
           ledc_update_duty(LEDC_LOW_SPEED_MODE, channel) == ESP_OK;
  }
  if (ledc_set_duty(LEDC_LOW_SPEED_MODE, channel, 0) != ESP_OK ||
      ledc_update_duty(LEDC_LOW_SPEED_MODE, channel) != ESP_OK) {
    return false;
  }
  digitalWrite(firstPin, value > 0.0f ? HIGH : LOW);
  digitalWrite(secondPin, value > 0.0f ? LOW : HIGH);
  return ledc_set_duty(LEDC_LOW_SPEED_MODE, channel, duty) == ESP_OK &&
         ledc_update_duty(LEDC_LOW_SPEED_MODE, channel) == ESP_OK;
}

void apply(float left, float right) {
  if (!driverReady) {
    return;
  }
  const bool leftOk = applyMotor(kLeftPwmChannel, PIN_MOTOR_IN1, PIN_MOTOR_IN2,
                                 left);
  const bool rightOk = applyMotor(kRightPwmChannel, PIN_MOTOR_IN3, PIN_MOTOR_IN4,
                                  right);
  if (!leftOk || !rightOk) {
    ledc_stop(LEDC_LOW_SPEED_MODE, kLeftPwmChannel, 0);
    ledc_stop(LEDC_LOW_SPEED_MODE, kRightPwmChannel, 0);
    digitalWrite(PIN_MOTOR_IN1, LOW);
    digitalWrite(PIN_MOTOR_IN2, LOW);
    digitalWrite(PIN_MOTOR_IN3, LOW);
    digitalWrite(PIN_MOTOR_IN4, LOW);
    driverReady = false;
    Serial.println("Motor driver disabled: PWM update failed.");
  }
}

void safetyTask(void *) {
  for (;;) {
    MotorControl::tick();
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
}

namespace MotorControl {
void begin() {
  if (!motorPinsValid()) {
    Serial.println("Motor driver disabled: assign six unique, verified GPIOs in BoardConfig.h.");
    return;
  }
  refreshSettings();

  pinMode(PIN_MOTOR_IN1, OUTPUT);
  pinMode(PIN_MOTOR_IN2, OUTPUT);
  pinMode(PIN_MOTOR_IN3, OUTPUT);
  pinMode(PIN_MOTOR_IN4, OUTPUT);
  digitalWrite(PIN_MOTOR_IN1, LOW);
  digitalWrite(PIN_MOTOR_IN2, LOW);
  digitalWrite(PIN_MOTOR_IN3, LOW);
  digitalWrite(PIN_MOTOR_IN4, LOW);

  ledc_timer_config_t timer = {};
  timer.speed_mode = LEDC_LOW_SPEED_MODE;
  timer.duty_resolution = kPwmResolution;
  timer.timer_num = kPwmTimer;
  timer.freq_hz = kPwmFrequency;
  timer.clk_cfg = LEDC_AUTO_CLK;
  if (ledc_timer_config(&timer) != ESP_OK) {
    Serial.println("Motor driver disabled: PWM timer could not be configured.");
    return;
  }
  ledc_channel_config_t leftChannel = {};
  leftChannel.gpio_num = PIN_MOTOR_ENA;
  leftChannel.speed_mode = LEDC_LOW_SPEED_MODE;
  leftChannel.channel = kLeftPwmChannel;
  leftChannel.intr_type = LEDC_INTR_DISABLE;
  leftChannel.timer_sel = kPwmTimer;
  leftChannel.duty = 0;
  leftChannel.hpoint = 0;
  ledc_channel_config_t rightChannel = leftChannel;
  rightChannel.gpio_num = PIN_MOTOR_ENB;
  rightChannel.channel = kRightPwmChannel;
  if (ledc_channel_config(&leftChannel) != ESP_OK ||
      ledc_channel_config(&rightChannel) != ESP_OK) {
    ledc_stop(LEDC_LOW_SPEED_MODE, kLeftPwmChannel, 0);
    ledc_stop(LEDC_LOW_SPEED_MODE, kRightPwmChannel, 0);
    Serial.println("Motor driver disabled: PWM channels could not be configured.");
    return;
  }
  driverReady = true;
  lastCommandAt = millis();
  if (xTaskCreatePinnedToCore(safetyTask, "motor-safety", 3072, nullptr, 3,
                              nullptr, 1) != pdPASS) {
    driverReady = false;
    Serial.println("Motor driver disabled: safety task could not be started.");
    return;
  }
  Serial.println("Motor control ready; PWM is enabled on ENA and ENB.");
}

bool available() {
  return driverReady;
}

void refreshSettings() {
  const RoverSettings &source = SettingsStore::settings;
  const DriveSettings newSettings = {
      source.maxSpeedPercent, source.commandTimeoutMs, source.rampPercentPerTick,
      source.leftTrimPercent, source.rightTrimPercent, source.invertLeft,
      source.invertRight};
  portENTER_CRITICAL(&motorMux);
  driveSettings = newSettings;
  portEXIT_CRITICAL(&motorMux);
}

void command(float x, float y) {
  if (!driverReady) {
    return;
  }
  portENTER_CRITICAL(&motorMux);
  const ControlMath::WheelCommand wheels = ControlMath::mix(
      x, y, driveSettings.maxSpeedPercent, driveSettings.leftTrimPercent,
      driveSettings.rightTrimPercent, driveSettings.invertLeft,
      driveSettings.invertRight);
  targetLeft = wheels.left;
  targetRight = wheels.right;
  lastCommandAt = millis();
  portEXIT_CRITICAL(&motorMux);
}

void stop() {
  portENTER_CRITICAL(&motorMux);
  stopPending = true;
  lastCommandAt = millis();
  portEXIT_CRITICAL(&motorMux);
}

void tick() {
  if (!driverReady) {
    return;
  }
  const uint32_t now = millis();
  float outputLeft = 0.0f;
  float outputRight = 0.0f;
  bool shouldApply = false;
  portENTER_CRITICAL(&motorMux);
  if (stopPending) {
    stopPending = false;
    targetLeft = 0.0f;
    targetRight = 0.0f;
    currentLeft = 0.0f;
    currentRight = 0.0f;
    shouldApply = true;
  } else if (now - lastCommandAt > driveSettings.commandTimeoutMs) {
    targetLeft = 0.0f;
    targetRight = 0.0f;
    currentLeft = 0.0f;
    currentRight = 0.0f;
    lastCommandAt = now;
    shouldApply = true;
  } else if (now - lastRampAt >= 20) {
    lastRampAt = now;
    const float rampStep = driveSettings.rampPercentPerTick / 100.0f;
    const auto approach = [rampStep](float current, float target) {
      if (current < target) {
        return std::min(target, current + rampStep);
      }
      return std::max(target, current - rampStep);
    };
    currentLeft = approach(currentLeft, targetLeft);
    currentRight = approach(currentRight, targetRight);
    shouldApply = true;
  }
  outputLeft = currentLeft;
  outputRight = currentRight;
  portEXIT_CRITICAL(&motorMux);
  if (shouldApply) {
    apply(outputLeft, outputRight);
  }
}
}
