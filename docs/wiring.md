# Wiring and safety bring-up

## Stop before applying motor power

Do not use two generic rectangular 9 V alkaline batteries in parallel as the assumed rover supply. Parallel wiring does not add voltage, and rectangular alkaline cells are generally not designed to provide the high sustained current that small motors and an ESP32-S3 camera can demand. Voltage sag can reset the ESP32 or overheat cells/wiring. The L298N also drops significant voltage and its onboard 5 V regulator is not assumed adequate for Wi-Fi/camera load.

Before powered testing:

1. Identify the yellow motors' rated voltage and stall current (measure safely with a current-limited bench supply if no datasheet is available).
2. Select a motor battery with suitable voltage and peak-current capability, and a separate regulated logic supply within the ESP32-S3 board's documented input range and current demand.
3. Connect grounds together. Keep motor current paths separate from the ESP32 supply path; use suitable wire, polarity protection, and a fuse/current limit.
4. Confirm the exact L298N module regulator/jumper arrangement and current/thermal limits. Never connect an L298N motor output to the ESP32 or its 5 V pin.
5. Test with wheels raised, a current-limited supply, and a reachable power disconnect. Do not enable motion until the web stop and timeout stop have been tested.

ESP32-S3 GPIOs are not 5 V tolerant. Confirm the L298N input-high requirement is compatible with 3.3 V logic for the specific module.

## Determine the exact board pinout

The AliExpress product title/link and “ESP32-S3 N16R8 CAM” label do not uniquely identify the PCB revision or camera wiring. Use the board schematic, clear silkscreen, or continuity checks to establish the actual GPIOs. Verify:

- All camera control, clock, sync, and D0-D7 signals for the OV2640 connector.
- Six distinct, output-capable motor GPIOs. Check for camera conflicts, flash/PSRAM use, USB/JTAG, boot strapping, and board peripherals.
- Whether the reset button is active-low and which GPIO it uses before configuring `PIN_FACTORY_RESET`.

The configured reset GPIO is checked for range, collisions with all configured motor/camera pins, and common ESP32-S3 boot-strapping GPIOs before firmware reads it. The firmware does not guess whether an arbitrary board button is active-low or safe to use during boot.

Edit only the corresponding definitions in `include/BoardConfig.h`. Replace each `-1` with its verified GPIO. `PIN_MOTOR_ENA`/`PIN_MOTOR_ENB` drive PWM, and `PIN_MOTOR_IN1` through `PIN_MOTOR_IN4` drive the H-bridge direction inputs. All six assignments must be unique. The motor service remains disabled otherwise. The camera service remains disabled until its required pins are all assigned.

At startup, firmware also refuses motor or camera initialization if pins are duplicated or a motor signal overlaps a camera signal. This check does not certify GPIO electrical suitability or exclude every board-specific peripheral/strapping conflict; use the exact board schematic and validate before applying power.

The firmware reserves LEDC timer 0/channel 0 for camera XCLK and timer 1/channels 2 and 3 for the two motor PWM outputs. Do not modify those allocations without checking that the camera clock and motor PWM remain on separate LEDC timers.

For PWM on ENA/ENB, remove the L298N module's ENA and ENB jumpers if they tie those pins permanently high. Follow the module's own instructions and never connect a GPIO to an output.

## Staged first test

1. With motors disconnected, flash the firmware, inspect Serial Monitor at 115200 baud, and confirm generated credentials and AP/portal availability.
2. Verify settings authentication, factory reset, and local firmware update behavior before motor tests.
3. Configure a verified pin map, build again, and test direction/PWM signals with the motor supply disconnected.
4. Use a current-limited motor supply and wheels raised. Test stop, browser disconnect, Wi-Fi loss, command timeout, ramp, inversion, trim, and heat/current before floor use.
5. Only after the camera pin map is verified, enable the camera and test QVGA video before increasing frame size.
