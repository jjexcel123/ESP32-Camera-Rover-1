#include "../include/PinValidation.h"
#include "../include/BoardConfig.h"

#include <cassert>

int main() {
  const int suppliedCameraGpios[] = {13, 12, 11, 10, 9, 8, 18,
                                     17, 16, 15, 7, 6, 5, 4};
  const int configuredCameraGpios[] = {
      PIN_CAM_XCLK, PIN_CAM_SIOD, PIN_CAM_SIOC, PIN_CAM_D0, PIN_CAM_D1,
      PIN_CAM_D2, PIN_CAM_D3, PIN_CAM_D4, PIN_CAM_D5, PIN_CAM_D6,
      PIN_CAM_D7, PIN_CAM_VSYNC, PIN_CAM_HREF, PIN_CAM_PCLK};
  assert(PinValidation::uniqueAssignedPins(configuredCameraGpios, 14, false));
  for (int pin : suppliedCameraGpios) {
    bool configured = false;
    for (int mappedPin : configuredCameraGpios) {
      configured = configured || pin == mappedPin;
    }
    assert(configured);
  }
  const int configuredMotorGpios[] = {
      PIN_MOTOR_ENA, PIN_MOTOR_IN1, PIN_MOTOR_IN2,
      PIN_MOTOR_IN3, PIN_MOTOR_IN4, PIN_MOTOR_ENB};
  assert(PinValidation::motorPinsValid(configuredMotorGpios, 6,
                                       configuredCameraGpios, 14));

  const int validMotors[] = {4, 5, 6, 7, 8, 9};
  const int validCamera[] = {10, 11, 12, 13, 14, 15, 16,
                             17, 18, 19, 20, 21, 22, 23};
  const int optionalCamera[] = {-1, -1};
  assert(PinValidation::motorPinsValid(validMotors, 6, validCamera, 14));
  assert(PinValidation::cameraPinsValid(validCamera, 14, optionalCamera, 2,
                                        validMotors, 6));

  const int duplicateMotors[] = {4, 5, 6, 7, 8, 8};
  assert(!PinValidation::motorPinsValid(duplicateMotors, 6, validCamera, 14));
  const int unsafeMotors[] = {0, 5, 6, 7, 8, 9};
  assert(!PinValidation::motorPinsValid(unsafeMotors, 6, validCamera, 14));
  const int psramMotor[] = {35, 5, 6, 7, 8, 9};
  assert(!PinValidation::motorPinsValid(psramMotor, 6, validCamera, 14));
  const int psramCamera[] = {35, 11, 12, 13, 14, 15, 16,
                             17, 18, 19, 20, 21, 22, 23};
  assert(!PinValidation::cameraPinsValid(psramCamera, 14, optionalCamera, 2,
                                         validMotors, 6));
  const int collidedCamera[] = {10, 11, 12, 13, 14, 15, 16,
                                17, 18, 19, 20, 21, 22, 4};
  assert(!PinValidation::cameraPinsValid(collidedCamera, 14, optionalCamera, 2,
                                         validMotors, 6));
  const int duplicateCamera[] = {10, 11, 12, 13, 14, 15, 16,
                                 17, 18, 19, 20, 21, 22, 22};
  assert(!PinValidation::cameraPinsValid(duplicateCamera, 14, optionalCamera, 2,
                                         validMotors, 6));
  const int badOptional[] = {-1, 50};
  assert(!PinValidation::cameraPinsValid(validCamera, 14, badOptional, 2,
                                         validMotors, 6));
  assert(PinValidation::factoryResetPinValid(-1, validMotors, 6, validCamera,
                                             14, optionalCamera, 2));
  assert(PinValidation::factoryResetPinValid(24, validMotors, 6, validCamera,
                                             14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(4, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(12, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(50, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(0, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(45, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  assert(!PinValidation::factoryResetPinValid(36, validMotors, 6, validCamera,
                                              14, optionalCamera, 2));
  return 0;
}
