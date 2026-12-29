#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>

class String {
 public:
  String() = default;
  String(const char *value) : value_(value == nullptr ? "" : value) {}
  String(const std::string &value) : value_(value) {}

  size_t length() const { return value_.length(); }
  bool isEmpty() const { return value_.empty(); }
  void reserve(size_t size) { value_.reserve(size); }
  const char *c_str() const { return value_.c_str(); }
  char operator[](size_t index) const { return value_[index]; }

  String &operator=(const char *value) {
    value_ = value == nullptr ? "" : value;
    return *this;
  }
  String &operator+=(const String &value) {
    value_ += value.value_;
    return *this;
  }
  String &operator+=(const char *value) {
    value_ += value == nullptr ? "" : value;
    return *this;
  }
  String &operator+=(char value) {
    value_ += value;
    return *this;
  }
  String &operator+=(int value) {
    value_ += std::to_string(value);
    return *this;
  }
  String &operator+=(unsigned int value) {
    value_ += std::to_string(value);
    return *this;
  }

  friend bool operator==(const String &left, const String &right) {
    return left.value_ == right.value_;
  }
  friend bool operator==(const String &left, const char *right) {
    return left.value_ == (right == nullptr ? "" : right);
  }

 private:
  std::string value_;
};

template <typename T, typename L, typename H>
T constrain(T value, L lower, H upper) {
  if (value < lower) return static_cast<T>(lower);
  if (value > upper) return static_cast<T>(upper);
  return value;
}

class FakeSerial {
 public:
  template <typename... Args>
  void printf(const char *, Args...) {}
  void println(const char *) {}
};

struct FakeEsp {
  uint64_t getEfuseMac() const { return 0x123456789ABCULL; }
};

inline FakeSerial Serial;
inline FakeEsp ESP;
