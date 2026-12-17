#pragma once

#include <string>
#include <vector>

namespace utils {
inline std::vector<std::string> split(const std::string &str, const std::string &del) {
  std::vector<std::string> tokens;
  size_t start = 0;
  size_t end = str.find(del);
  // Sliding window
  while (end != std::string::npos) {
    tokens.push_back(str.substr(start, end - start));
    start = end + del.length();
    end = str.find(del, start);
  }

  // grab last token
  tokens.push_back(str.substr(start));
  return tokens;
}

inline std::vector<std::string> split(const std::string &str, const char del) {
  std::vector<std::string> tokens;
  size_t start = 0;
  size_t end = str.find(del);
  // Sliding window
  while (end != std::string::npos) {
    tokens.push_back(str.substr(start, end - start));
    start = end + 1;
    end = str.find(del, start);
  }

  // grab last token
  tokens.push_back(str.substr(start));
  return tokens;
}
} // namespace utils
