# Setup and firmware update

## Arduino IDE build

The initial supported baseline is **Arduino-ESP32 core 3.0.7** (pinned for reproducibility). Arduino-ESP32's bundled `WebServer`, `DNSServer`, `Preferences`, `Update`, Wi-Fi APIs, and `esp_camera` are used; the project adds no third-party library dependencies.

1. Install Arduino IDE 2.x and Espressif's `esp32` Boards Manager package version 3.0.7.
2. Ensure the sketch directory is named `ESP32-Camera-Rover-1` to match `ESP32-Camera-Rover-1.ino`, then open that sketch. Choose the board definition matching the physical module. A generic ESP32-S3 Dev Module is only a starting point.
3. Configure 16 MB flash and OPI PSRAM to match the N16R8 module. Select the custom partition table from `partitions.csv` (two OTA app slots, each 6 MB). Confirm these menu choices against the board.
4. Review `include/BoardConfig.h`. Camera and motor GPIOs have candidate mappings for the supplied board; confirm wiring and leave the SD slot unused with the default motor map.
5. Compile and upload over USB/serial. Keep a recovery USB connection available.

The supplied board photos appear to show an ESP32-S3-WROOM CAM board and a camera flex marked `TY-OV3660`, which conflicts with the originally specified OV2640. Confirm camera initialization with motor power disconnected, and verify the exact PCB revision and motor wiring before applying motor power.

## First boot and captive portal

At first boot the device generates a unique SSID, WPA2 passphrase, and admin password, saves them in NVS, and prints them once to Serial Monitor at 115200 baud. Record these credentials before disconnecting serial. The portal is at `http://192.168.4.1/`; automatic captive-portal popups vary by phone OS, so open that address manually if needed.

The AP starts in standalone mode. In the authenticated settings panel, configure an optional home Wi-Fi SSID/password to enable AP+station mode. Home Wi-Fi passwords must be blank for an open network or 8–63 characters for WPA/WPA2. The setup AP remains active. Changing saved settings restarts the rover. Passwords are write-only and never returned by the settings API.

Drive commands, settings, resets, and firmware updates use HTTP Basic Authentication; enter the administrator password in the portal's Administrator section (username `admin`). Login credentials are held only in the current page session and are cleared on logout/page close. This project is intended for a trusted local rover network, not the public internet. HTTP does not encrypt credentials or video. Do not expose the AP or portal through a router or port forwarding.

## Local firmware update

1. Build the firmware with the same partition table and core version; export the compiled binary from Arduino IDE (`Sketch > Export Compiled Binary`).
2. Join the rover AP (or reach it on the configured home network), open the portal, authenticate, select the compiled `.bin`, and upload.
3. Keep power stable and do not interrupt the upload. The device verifies/writes through ESP32 `Update` to the inactive OTA app slot and reboots on success.
4. If an image does not boot, use the USB/serial recovery process and reflash a known-good image.

The OTA app slots provide an alternate upload target; automatic application-health rollback is not claimed because it depends on bootloader rollback configuration beyond this sketch.
