#pragma once

#include <string>

// Looks for "--flag=value" in argv and returns value, or def if absent.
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
