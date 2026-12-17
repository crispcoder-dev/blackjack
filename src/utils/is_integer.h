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

  for (size_t j = i; j < source.length(); ++j) {
    if (source[j] < '0' || source[j] > '9') {
      return false;
    }
  }

  // Every caller parses the validated string with std::stoi, which throws
  // std::out_of_range if the value doesn't fit in an int. Reject anything
  // that couldn't possibly fit (11+ digits) and, for exactly 10 digits,
  // anything whose magnitude exceeds the relevant bound (INT_MAX for a
  // positive value, INT_MIN's magnitude for a negative one) so std::stoi
  // never throws.
  const size_t digit_count = source.length() - i;
  if (digit_count >= 11) {
    return false;
  }
  if (digit_count == 10) {
    const bool is_negative = (source[0] == '-');
    const char *limit = is_negative ? "2147483648" : "2147483647";
    if (source.compare(i, digit_count, limit) > 0) {
      return false;
    }
  }

  return true;
}

} // namespace utils
