#pragma once

#include <algorithm>
#include <string>

namespace Utils {

static inline void toLower(std::string &str) {
  std::transform(
      str.begin(),
      str.end(),
      str.begin(),
      [](unsigned char ch) { return std::tolower(ch); });
}

}; // namespace Utils
