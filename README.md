# ESP32 Camera Rover

Version `0.1.10` starter firmware for a two-motor ESP32-S3 camera rover using an L298N.

The default L298N map in [`include/BoardConfig.h`](include/BoardConfig.h) assigns `ENA/IN1/IN2/IN3/IN4/ENB` to GPIO `1/2/14/38/39/40`. GPIO38-40 are SD-slot signals, so this mapping requires leaving the SD slot unused. Confirm the wiring before powering motors. The camera map uses the supplied GPIO set and common ESP32-S3-WROOM CAM signal mapping; verify camera operation with motor power disconnected.

## Features

- Standalone WPA2 access point by default, wildcard DNS captive-portal redirect, and optional home Wi-Fi client mode while retaining the AP.
- Mobile-first browser controls: touch joystick, direction buttons, desktop WASD/arrow keys, live speed scaling, and an authenticated drive API.
- All six L298N signals are separately assigned; PWM is applied to `ENA` and `ENB`.
- Motor output is disabled until six unique GPIOs are configured. Commands have a short configurable timeout, immediate stop, conservative output cap, configurable acceleration, trim, and direction inversion.
- Camera and motor GPIO maps are checked for duplicates and cross-service collisions before either hardware service starts.
- Camera MJPEG server on port 81, with conservative QVGA default and configurable VGA/SVGA modes.
- NVS settings, generated first-boot credentials, authenticated settings and firmware upload, and web factory reset.
- Explicit in-page admin login for authenticated fetch-based controls/settings and OTA upload.
- Physical factory-reset GPIO is checked against configured motor and camera assignments before use.
- Two OTA application slots using the included 16 MB partition table.

## First build

1. Use Arduino IDE 2.x and install **esp32 by Espressif Systems version 3.0.7** through Boards Manager. No third-party Arduino libraries are used.
2. Download/clone the repository and ensure its sketch folder is named `ESP32-Camera-Rover-1` (same as the `.ino` basename). Open `ESP32-Camera-Rover-1.ino`. Select the ESP32-S3 Dev Module or the closest matching board definition.
3. Set the flash size to 16 MB, PSRAM to OPI PSRAM, and partition scheme to **Custom** using `partitions.csv`. Confirm flash/PSRAM mode and USB settings against your actual board documentation.
4. Use the IDE's compile action. On first upload use a USB/serial connection and record the generated AP and administrator credentials from Serial Monitor at 115200 baud.
5. Complete the hardware mapping and safety checks in [`docs/wiring.md`](docs/wiring.md) before connecting motor power or enabling any GPIO outputs.

The supplied board photos appear to show an ESP32-S3-WROOM CAM board and a camera flex marked `TY-OV3660`, differing from the originally described OV2640. The supplied camera GPIO set matches the common ESP32-S3-WROOM CAM camera map; the exact board revision and sensor are still unconfirmed. See [`docs/wiring.md`](docs/wiring.md) before powering motors.

## Project structure

```text
ESP32-Camera-Rover-1.ino startup and service loop
include/                board pins, defaults, pure drive-mixing math
src/                    camera, network, portal, settings, and motor services
tests/                  host-side logic and settings tests
docs/                   wiring, setup, operation, and recovery
partitions.csv          16 MB layout with two 6 MB OTA app slots
CHANGELOG.md            release history
```

See [`docs/setup.md`](docs/setup.md) for build, captive-portal, and OTA instructions. Hardware testing remains necessary; no software build can verify an unprovided pinout or power design.

Run all host-side drive, pin-map, settings, and OTA partition checks from the repository root with:

```sh
./tests/run-host-tests.sh
```
