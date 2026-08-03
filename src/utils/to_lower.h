#pragma once

#include <algorithm>
#include <string>

namespace utils {

static inline void to_lower(std::string &str) {
  std::transform(
      str.begin(),
      str.end(),
      str.begin(),
      [](unsigned char ch) { return std::tolower(ch); });
}

}; // namespace utils
