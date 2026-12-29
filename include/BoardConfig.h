#pragma once

// Replace every -1 with a verified GPIO for this exact ESP32-S3 CAM board.
// Do not assume that board labels, GPIO numbers, and camera wiring match
// another board sold under a similar product name.
#define PIN_MOTOR_ENA (-1)
#define PIN_MOTOR_IN1 (-1)
#define PIN_MOTOR_IN2 (-1)
#define PIN_MOTOR_IN3 (-1)
#define PIN_MOTOR_IN4 (-1)
#define PIN_MOTOR_ENB (-1)

// OV2640 camera wiring. pin_pwdn and pin_reset may remain -1 only if the
// corresponding camera signals are not connected on the verified board.
#define PIN_CAM_PWDN (-1)
#define PIN_CAM_RESET (-1)
#define PIN_CAM_XCLK (-1)
#define PIN_CAM_SIOD (-1)
#define PIN_CAM_SIOC (-1)
#define PIN_CAM_D0 (-1)
#define PIN_CAM_D1 (-1)
#define PIN_CAM_D2 (-1)
#define PIN_CAM_D3 (-1)
#define PIN_CAM_D4 (-1)
#define PIN_CAM_D5 (-1)
#define PIN_CAM_D6 (-1)
#define PIN_CAM_D7 (-1)
#define PIN_CAM_VSYNC (-1)
#define PIN_CAM_HREF (-1)
#define PIN_CAM_PCLK (-1)

// Optional active-low reset button; leave disabled until its pin is verified.
#define PIN_FACTORY_RESET (-1)
