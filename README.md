# RoverFirmware

Version `0.1.3` starter firmware for a two-motor ESP32-S3/OV2640 rover using an L298N.

**Hardware-specific GPIO assignments are deliberately unconfigured.** All motor and camera pins are `-1` in [`include/BoardConfig.h`](include/BoardConfig.h), which disables those outputs safely until you verify the exact board pinout. The AP, portal, settings, UI, and OTA code can be built independently of that mapping.

## Features

- Standalone WPA2 access point by default, wildcard DNS captive-portal redirect, and optional home Wi-Fi client mode while retaining the AP.
- Mobile-first browser controls: touch joystick, direction buttons, desktop WASD/arrow keys, live speed scaling, and an authenticated drive API.
- All six L298N signals are separately assigned; PWM is applied to `ENA` and `ENB`.
- Motor output is disabled until six unique GPIOs are configured. Commands have a short configurable timeout, immediate stop, conservative output cap, configurable acceleration, trim, and direction inversion.
- Camera and motor GPIO maps are checked for duplicates and cross-service collisions before either hardware service starts.
- OV2640 MJPEG server on port 81, with conservative QVGA default and configurable VGA/SVGA modes.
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

The ESP32-S3 CAM model supplied in the order description is not sufficient to determine its camera GPIO map. Do not copy a pin map from a visually similar board. The initial firmware intentionally reports camera/motors unavailable until valid mappings are set.

## Project structure

```text
ESP32-Camera-Rover-1.ino startup and service loop
include/                board pins, defaults, pure drive-mixing math
src/                    camera, network, portal, settings, and motor services
tests/                  host-side drive-mixing tests
docs/                   wiring, setup, operation, and recovery
partitions.csv          16 MB layout with two 6 MB OTA app slots
CHANGELOG.md            release history
```

See [`docs/setup.md`](docs/setup.md) for build, captive-portal, and OTA instructions. Hardware testing remains necessary; no software build can verify an unprovided pinout or power design.

Host-side drive, pin-map validation, trim-validation, settings-persistence, and settings-JSON tests can be run with:

```sh
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tests/control_math_test.cpp -o /tmp/rover-control-math-test
/tmp/rover-control-math-test
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tests/pin_validation_test.cpp -o /tmp/rover-pin-validation-test
/tmp/rover-pin-validation-test
g++ -std=c++17 -Wall -Wextra -Werror -Itests/stubs -Iinclude -Isrc tests/settings_validation_test.cpp -o /tmp/rover-settings-validation-test
/tmp/rover-settings-validation-test
g++ -std=c++17 -Wall -Wextra -Werror -Itests/stubs -Iinclude -Isrc tests/settings_persistence_test.cpp src/SettingsStore.cpp -o /tmp/rover-settings-persistence-test
/tmp/rover-settings-persistence-test
```
