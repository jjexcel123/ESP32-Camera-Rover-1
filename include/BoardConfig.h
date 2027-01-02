#pragma once

// L298N: ENA/ENB are PWM enables; IN1-IN4 are direction inputs.
// GPIO38-40 are SD-slot signals; leave the SD slot unused with this mapping.
#define PIN_MOTOR_ENA 1
#define PIN_MOTOR_IN1 2
#define PIN_MOTOR_IN2 14
#define PIN_MOTOR_IN3 38
#define PIN_MOTOR_IN4 39
#define PIN_MOTOR_ENB 40

// Camera map for the supplied GPIO set, matching the common ESP32-S3-WROOM
// CAM layout. Confirm the exact board revision before enabling motor GPIOs.
#define PIN_CAM_PWDN (-1)
#define PIN_CAM_RESET (-1)
#define PIN_CAM_XCLK 15
#define PIN_CAM_SIOD 4
#define PIN_CAM_SIOC 5
#define PIN_CAM_D0 11
#define PIN_CAM_D1 9
#define PIN_CAM_D2 8
#define PIN_CAM_D3 10
#define PIN_CAM_D4 12
#define PIN_CAM_D5 18
#define PIN_CAM_D6 17
#define PIN_CAM_D7 16
#define PIN_CAM_VSYNC 6
#define PIN_CAM_HREF 7
#define PIN_CAM_PCLK 13

// Optional active-low reset button; leave disabled until its pin is verified.
#define PIN_FACTORY_RESET (-1)
