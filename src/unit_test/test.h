#pragma once

#include <string>

class Test {
public:
  virtual ~Test() {}
  virtual std::string getName() const = 0;
  virtual bool run() = 0; // returns true on success
};
