#pragma once

#include <string>

namespace utils {

inline bool is_integer(const std::string &source) {
  if (source.empty()) {
    return false;
  }

  size_t i = 0;
  if (source[0] == '+' || source[0] == '-') {
    i = 1;
  }

  if (i == source.length()) {
    return false;
  }

  for (; i < source.length(); ++i) {
    if (source[i] < '0' || source[i] > '9') {
      return false;
    }
  }
  return true;
}

} // namespace utils
