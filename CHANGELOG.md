# Changelog

## 0.1.10 - L298N GPIO mapping

- Assign motor enable and direction signals to GPIO1, 2, 14, and SD-slot GPIO38-40.
- Document that the SD slot must remain unused with this mapping.

## 0.1.9 - Camera board pin map

- Configure the supplied ESP32-S3-WROOM CAM camera GPIO set using its common signal mapping.
- Reject GPIO35-37, reserved for this board's PSRAM, in motor, camera, and reset pin validation.

## 0.1.8 - Home Wi-Fi password validation

- Reject non-empty home Wi-Fi passwords shorter than WPA2's 8-character minimum in portal updates and saved settings.
- Avoid sending a redundant zero-drive command after the STOP button is released.

## 0.1.7 - Immediate stop control

- Route the STOP button and Space key through the immediate-stop API instead of the ramped zero-speed drive command.

## 0.1.6 - Basic authentication header handling

- Collect the `Authorization` request header required by Arduino-ESP32 `WebServer::authenticate`.

## 0.1.5 - One-command host checks

- Add a single host test runner for drive math, pin mapping, settings, and OTA partition checks.

## 0.1.4 - Reset pin boot safety

- Reject common ESP32-S3 boot-strapping GPIOs for the optional boot-held factory-reset button.

## 0.1.3 - Portal login and reset pin safety

- Add an explicit page-session administrator login for fetch-based drive, settings, factory-reset, and OTA requests.
- Use UTF-8-safe Basic Authentication header construction and stop the rover before logout.
- Reject a factory-reset pin that is invalid or overlaps a motor or camera assignment.
- Evaluate the drive timeout timestamp while holding the motor state lock.

## 0.1.2 - Arduino sketch layout

- Name the root sketch after the repository so Arduino IDE can open the root folder as a sketch.
- Document a USB erase/reflash recovery path if generated credentials are lost before the reset button is mapped.

## 0.1.1 - Pin-map and settings validation

- Reject duplicate/colliding camera and motor GPIO assignments before hardware initialization.
- Validate, save, reload, and report left/right motor trims from the authenticated settings API.
- Add host tests for pin validation, trim ranges, NVS persistence behavior, and settings JSON escaping.

## 0.1.0 - Initial implementation

- Added an Arduino IDE ESP32-S3 project with separately configurable six-signal L298N and camera pins.
- Added safe-by-default disabled motor/camera outputs, joystick/buttons/keyboard UI, PWM mixing, motor watchdog, ramp, trims, and inversions.
- Added WPA2 AP, captive DNS and portal, optional home Wi-Fi, persisted settings, generated first-boot credentials, admin authentication, local OTA upload, and MJPEG streaming.
- Added 16 MB OTA partition table, setup/wiring/operations docs, and host tests for drive mixing.
