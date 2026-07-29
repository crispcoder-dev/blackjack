#pragma once

#include <iostream>
#include <string>

#include "utils/trim.h"

namespace Utils {

inline bool receiveInput(std::istream &in, std::string &output) {
  if (!std::getline(in, output)) {
    return false;
  }

  // Filter unnecessary white space.
  trim(output);

  return true;
}

} // namespace Utils
