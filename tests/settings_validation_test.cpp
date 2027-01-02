#include "../include/SettingsValidation.h"

#include <cassert>

int main() {
  uint8_t left = 0;
  uint8_t right = 0;
  assert(SettingsValidation::parseTrimPercent("50", left) && left == 50);
  assert(SettingsValidation::parseTrimPercent("137", right) && right == 137);
  assert(SettingsValidation::parseTrimPercent("150", right) && right == 150);
  assert(!SettingsValidation::parseTrimPercent("49", left));
  assert(!SettingsValidation::parseTrimPercent("151", right));
  assert(!SettingsValidation::parseTrimPercent("100x", left));
  assert(!SettingsValidation::parseTrimPercent("", left));
  assert(!SettingsValidation::parseTrimPercent(nullptr, left));
  assert(SettingsValidation::validHomeWifiPassword(String("")));
  assert(SettingsValidation::validHomeWifiPassword(String("12345678")));
  assert(SettingsValidation::validHomeWifiPassword(String("123456789012345678901234567890123456789012345678901234567890123")));
  assert(!SettingsValidation::validHomeWifiPassword(String("1234567")));
  assert(!SettingsValidation::validHomeWifiPassword(String("1234567890123456789012345678901234567890123456789012345678901234")));
  return 0;
}
