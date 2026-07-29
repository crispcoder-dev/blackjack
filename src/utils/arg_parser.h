#pragma once

#include <string>

namespace Utils {
/**
 * Scans argv for the first occurrence of flag=value and returns the value
 * Returns the provided default paramter def if the flag is not found.
 */
inline std::string GetArg(int argc,
                          char **argv,
                          const std::string &flag,
                          const std::string &def) {
  const std::string prefix = flag + "=";
  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    if (arg.compare(0, prefix.size(), prefix) == 0) {
      return arg.substr(prefix.size());
    }
  }
  return def;
}
}; // namespace Utils
