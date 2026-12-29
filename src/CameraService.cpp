#include "CameraService.h"

#include <Arduino.h>
#include <WiFi.h>
#include "esp_camera.h"
#include "../include/BoardConfig.h"
#include "../include/PinValidation.h"
#include "SettingsStore.h"

namespace {
WiFiServer streamServer(81);
bool cameraReady = false;

bool requiredCameraPinsAreConfigured() {
  const int pins[] = {PIN_CAM_XCLK, PIN_CAM_SIOD, PIN_CAM_SIOC, PIN_CAM_D0,
                      PIN_CAM_D1, PIN_CAM_D2, PIN_CAM_D3, PIN_CAM_D4,
                      PIN_CAM_D5, PIN_CAM_D6, PIN_CAM_D7, PIN_CAM_VSYNC,
                      PIN_CAM_HREF, PIN_CAM_PCLK};
  const int optionalPins[] = {PIN_CAM_PWDN, PIN_CAM_RESET};
  const int motorPins[] = {PIN_MOTOR_ENA, PIN_MOTOR_IN1, PIN_MOTOR_IN2,
                           PIN_MOTOR_IN3, PIN_MOTOR_IN4, PIN_MOTOR_ENB};
  return PinValidation::cameraPinsValid(
      pins, sizeof(pins) / sizeof(pins[0]), optionalPins,
      sizeof(optionalPins) / sizeof(optionalPins[0]), motorPins,
      sizeof(motorPins) / sizeof(motorPins[0]));
}

framesize_t frameSizeForSetting(uint8_t setting) {
  switch (setting) {
    case 1: return FRAMESIZE_VGA;
    case 2: return FRAMESIZE_SVGA;
    default: return FRAMESIZE_QVGA;
  }
}

void streamTask(void *) {
  for (;;) {
    WiFiClient client = streamServer.available();
    if (!client) {
      vTaskDelay(pdMS_TO_TICKS(20));
      continue;
    }
    client.setNoDelay(true);
    client.print("HTTP/1.1 200 OK\r\n"
                 "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n"
                 "Cache-Control: no-store\r\n"
                 "Connection: close\r\n\r\n");
    while (client.connected() && WiFi.getMode() != WIFI_OFF) {
      camera_fb_t *frame = esp_camera_fb_get();
      if (frame == nullptr) {
        Serial.println("Camera frame capture failed.");
        break;
      }
      client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                    static_cast<unsigned>(frame->len));
      const size_t written = client.write(frame->buf, frame->len);
      client.print("\r\n");
      esp_camera_fb_return(frame);
      if (written != frame->len) {
        break;
      }
      vTaskDelay(pdMS_TO_TICKS(30));
    }
    client.stop();
  }
}
}

namespace CameraService {
bool begin() {
  if (!requiredCameraPinsAreConfigured()) {
    Serial.println("Camera disabled: assign its verified OV2640 GPIO map in BoardConfig.h.");
    return false;
  }

  camera_config_t config = {};
  // Motor PWM reserves timer 1/channels 2 and 3; keep camera XCLK on timer 0/channel 0.
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = PIN_CAM_D0;
  config.pin_d1 = PIN_CAM_D1;
  config.pin_d2 = PIN_CAM_D2;
  config.pin_d3 = PIN_CAM_D3;
  config.pin_d4 = PIN_CAM_D4;
  config.pin_d5 = PIN_CAM_D5;
  config.pin_d6 = PIN_CAM_D6;
  config.pin_d7 = PIN_CAM_D7;
  config.pin_xclk = PIN_CAM_XCLK;
  config.pin_pclk = PIN_CAM_PCLK;
  config.pin_vsync = PIN_CAM_VSYNC;
  config.pin_href = PIN_CAM_HREF;
  config.pin_sccb_sda = PIN_CAM_SIOD;
  config.pin_sccb_scl = PIN_CAM_SIOC;
  config.pin_pwdn = PIN_CAM_PWDN;
  config.pin_reset = PIN_CAM_RESET;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = frameSizeForSetting(SettingsStore::settings.cameraSize);
  config.jpeg_quality = SettingsStore::settings.cameraQuality;
  config.fb_count = psramFound() ? 2 : 1;
  config.fb_location = psramFound() ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;

  const esp_err_t result = esp_camera_init(&config);
  if (result != ESP_OK) {
    Serial.printf("Camera initialization failed: 0x%x\n", result);
    return false;
  }
  streamServer.begin();
  cameraReady = true;
  if (xTaskCreatePinnedToCore(streamTask, "camera-stream", 4096, nullptr, 1,
                              nullptr, 0) != pdPASS) {
    cameraReady = false;
    esp_camera_deinit();
    Serial.println("Camera stream task could not be started.");
    return false;
  }
  Serial.println("OV2640 MJPEG stream ready at http://192.168.4.1:81/stream");
  return true;
}

bool available() {
  return cameraReady;
}
}
