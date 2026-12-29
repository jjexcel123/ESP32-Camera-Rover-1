#pragma once

#include <cstdint>
#include <cstdlib>

namespace SettingsValidation {

inline bool parseTrimPercent(const char *text, uint8_t &percent) {
  if (text == nullptr || *text == '\0') {
    return false;
  }
  char *end = nullptr;
  const long parsed = strtol(text, &end, 10);
  if (end == text || *end != '\0' || parsed < 50 || parsed > 150) {
    return false;
  }
  percent = static_cast<uint8_t>(parsed);
  return true;
}

}  // namespace SettingsValidation
