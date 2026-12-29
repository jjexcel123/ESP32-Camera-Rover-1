# Changelog

## 0.1.1 - Pin-map and settings validation

- Reject duplicate/colliding camera and motor GPIO assignments before hardware initialization.
- Validate, save, reload, and report left/right motor trims from the authenticated settings API.
- Add host tests for pin validation, trim ranges, NVS persistence behavior, and settings JSON escaping.

## 0.1.0 - Initial implementation

- Added an Arduino IDE ESP32-S3 project with separately configurable six-signal L298N and OV2640 pins.
- Added safe-by-default disabled motor/camera outputs, joystick/buttons/keyboard UI, PWM mixing, motor watchdog, ramp, trims, and inversions.
- Added WPA2 AP, captive DNS and portal, optional home Wi-Fi, persisted settings, generated first-boot credentials, admin authentication, local OTA upload, and MJPEG streaming.
- Added 16 MB OTA partition table, setup/wiring/operations docs, and host tests for drive mixing.
