#include "../include/ControlMath.h"

#include <cassert>
#include <cmath>

int main() {
  using ControlMath::mix;
  const auto stopped = mix(0, 0, 35, 100, 100, false, false);
  assert(stopped.left == 0 && stopped.right == 0);

  const auto forward = mix(0, 1, 35, 100, 100, false, false);
  assert(std::fabs(forward.left - 0.35f) < 0.001f);
  assert(std::fabs(forward.right - 0.35f) < 0.001f);

  const auto partial = mix(0, 0.5f, 70, 100, 100, false, false);
  assert(std::fabs(partial.left - 0.35f) < 0.001f);
  assert(std::fabs(partial.right - 0.35f) < 0.001f);
  const auto quarter = mix(0, 0.25f, 70, 100, 100, false, false);
  assert(std::fabs(quarter.left - 0.175f) < 0.001f);
  const auto full = mix(0, 1, 70, 100, 100, false, false);
  assert(std::fabs(full.left - 0.70f) < 0.001f);

  const auto diagonal = mix(0.5f, 0.5f, 70, 100, 100, false, false);
  assert(diagonal.left > 0.49f && diagonal.left < 0.50f);
  assert(std::fabs(diagonal.right) < 0.001f);

  const auto leftTurn = mix(-1, 0, 50, 100, 100, false, false);
  assert(leftTurn.left < 0 && leftTurn.right > 0);

  const auto trimmed = mix(0, 1, 40, 50, 150, false, false);
  assert(std::fabs(trimmed.left - 0.2f) < 0.001f);
  assert(std::fabs(trimmed.right - 0.4f) < 0.001f);

  const auto inverted = mix(0, 1, 30, 100, 100, true, false);
  assert(inverted.left < 0 && inverted.right > 0);
  return 0;
}
