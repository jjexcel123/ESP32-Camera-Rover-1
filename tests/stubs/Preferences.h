#pragma once

#include <cstdint>
#include <map>
#include <string>

#include "Arduino.h"

class Preferences {
 public:
  bool begin(const char *, bool = false) { return true; }
  void end() {}

  bool isKey(const char *key) const { return values_.count(key) != 0; }
  bool clear() {
    values_.clear();
    return true;
  }

  size_t putString(const char *key, const String &value) {
    values_[key] = value.c_str();
    return value.length();
  }
  String getString(const char *key, const String &fallback = String()) const {
    const auto value = values_.find(key);
    return value == values_.end() ? fallback : String(value->second);
  }

  size_t putUChar(const char *key, uint8_t value) {
    values_[key] = std::to_string(value);
    return 1;
  }
  uint8_t getUChar(const char *key, uint8_t fallback = 0) const {
    const auto value = values_.find(key);
    return value == values_.end() ? fallback : static_cast<uint8_t>(std::stoul(value->second));
  }

  size_t putUShort(const char *key, uint16_t value) {
    values_[key] = std::to_string(value);
    return 2;
  }
  uint16_t getUShort(const char *key, uint16_t fallback = 0) const {
    const auto value = values_.find(key);
    return value == values_.end() ? fallback : static_cast<uint16_t>(std::stoul(value->second));
  }

  size_t putBool(const char *key, bool value) {
    values_[key] = value ? "1" : "0";
    return 1;
  }
  bool getBool(const char *key, bool fallback = false) const {
    const auto value = values_.find(key);
    return value == values_.end() ? fallback : value->second == "1";
  }

 private:
  inline static std::map<std::string, std::string> values_;
};
