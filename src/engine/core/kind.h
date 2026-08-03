#pragma once

#include <cstring>
#include <string>
#include <unordered_set>

class Kind {
public:
  /**
   * Allows string literals to be saved as a kind in intergace files
   * with constant lookup.
   */
  constexpr explicit Kind(const char *name) : name_(name) {}

  /**
   * Allows construction of a kind from a string and preserved the data via interning.
   */
  explicit Kind(const std::string &name) : name_(intern(name)) {}

  bool operator<(const Kind &o) const {
    return std::strcmp(name_, o.name_) < 0;
  }
  bool operator==(const Kind &o) const {
    return std::strcmp(name_, o.name_) == 0;
  }
  bool operator!=(const Kind &o) const {
    return !(*this == o);
  }

  const char *name() const {
    return name_;
  }

protected:
  const char *name_;

private:
  static const char *intern(const std::string &s) {
    static std::unordered_set<std::string> pool;
    return pool.insert(s).first->c_str();
  }
};
