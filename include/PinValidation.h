#pragma once

#include <cstddef>

namespace PinValidation {

inline bool validGpio(int pin) {
  return pin >= 0 && pin < 49;
}

inline bool reservedBoardGpio(int pin) {
  return pin == 35 || pin == 36 || pin == 37;
}

inline bool uniqueAssignedPins(const int *pins, size_t count,
                               bool allowUnassigned) {
  for (size_t i = 0; i < count; ++i) {
    if (pins[i] < 0) {
      if (!allowUnassigned) {
        return false;
      }
      continue;
    }
    if (!validGpio(pins[i])) {
      return false;
    }
    for (size_t j = i + 1; j < count; ++j) {
      if (pins[i] == pins[j]) {
        return false;
      }
    }
  }
  return true;
}

inline bool collide(const int *first, size_t firstCount,
                    const int *second, size_t secondCount) {
  for (size_t i = 0; i < firstCount; ++i) {
    if (first[i] < 0) {
      continue;
    }
    for (size_t j = 0; j < secondCount; ++j) {
      if (first[i] == second[j]) {
        return true;
      }
    }
  }
  return false;
}

inline bool motorPinsValid(const int *motorPins, size_t motorCount,
                           const int *cameraPins, size_t cameraCount) {
  if (!uniqueAssignedPins(motorPins, motorCount, false)) {
    return false;
  }
  for (size_t i = 0; i < motorCount; ++i) {
    if (motorPins[i] == 0 || motorPins[i] == 3 ||
        motorPins[i] == 45 || motorPins[i] == 46 ||
        reservedBoardGpio(motorPins[i])) {
      return false;
    }
  }
  return !collide(motorPins, motorCount, cameraPins, cameraCount);
}

inline bool cameraPinsValid(const int *requiredPins, size_t requiredCount,
                            const int *optionalPins, size_t optionalCount,
                            const int *motorPins, size_t motorCount) {
  if (!uniqueAssignedPins(requiredPins, requiredCount, false) ||
      !uniqueAssignedPins(optionalPins, optionalCount, true)) {
    return false;
  }
  for (size_t i = 0; i < requiredCount; ++i) {
    if (reservedBoardGpio(requiredPins[i])) {
      return false;
    }
  }
  for (size_t i = 0; i < optionalCount; ++i) {
    if (optionalPins[i] < 0) {
      continue;
    }
    if (reservedBoardGpio(optionalPins[i])) {
      return false;
    }
    for (size_t j = 0; j < requiredCount; ++j) {
      if (optionalPins[i] == requiredPins[j]) {
        return false;
      }
    }
  }
  return !collide(requiredPins, requiredCount, motorPins, motorCount) &&
         !collide(optionalPins, optionalCount, motorPins, motorCount);
}

inline bool factoryResetPinValid(int resetPin,
                                 const int *motorPins, size_t motorCount,
                                 const int *requiredCameraPins, size_t requiredCount,
                                 const int *optionalCameraPins, size_t optionalCount) {
  if (resetPin < 0) {
    return true;
  }
  if (!validGpio(resetPin) || resetPin == 0 || resetPin == 3 ||
      resetPin == 45 || resetPin == 46 ||
      reservedBoardGpio(resetPin) ||
      collide(&resetPin, 1, motorPins, motorCount) ||
      collide(&resetPin, 1, requiredCameraPins, requiredCount) ||
      collide(&resetPin, 1, optionalCameraPins, optionalCount)) {
    return false;
  }
  return true;
}

}  // namespace PinValidation
