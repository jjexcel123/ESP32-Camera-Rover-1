#include "../include/PinValidation.h"

#include <cassert>

int main() {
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
  return 0;
}
