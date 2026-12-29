#pragma once

#include <algorithm>
#include <cmath>

namespace ControlMath {

struct WheelCommand {
  float left;
  float right;
};

inline float clampUnit(float value) {
  return std::max(-1.0f, std::min(1.0f, value));
}

inline WheelCommand mix(float x, float y, float maxSpeedPercent,
                        float leftTrimPercent, float rightTrimPercent,
                        bool invertLeft, bool invertRight) {
  x = clampUnit(x);
  y = clampUnit(y);
  const float magnitude = std::min(1.0f, std::sqrt(x * x + y * y));
  if (magnitude == 0.0f) {
    return {0.0f, 0.0f};
  }
  const float directionX = x / magnitude;
  const float directionY = y / magnitude;
  const float leftDirection = directionY + directionX;
  const float rightDirection = directionY - directionX;
  const float largest = std::max(std::fabs(leftDirection), std::fabs(rightDirection));
  const float outputCap = clampUnit(maxSpeedPercent / 100.0f);
  const float scale = magnitude * outputCap / largest;
  const float left = leftDirection * scale * (leftTrimPercent / 100.0f) *
                     (invertLeft ? -1.0f : 1.0f);
  const float right = rightDirection * scale * (rightTrimPercent / 100.0f) *
                      (invertRight ? -1.0f : 1.0f);
  return {std::max(-outputCap, std::min(outputCap, left)),
          std::max(-outputCap, std::min(outputCap, right))};
}

}  // namespace ControlMath
