#pragma once

#include <string>

class CLITest {
public:
  virtual ~CLITest() {}
  virtual std::string getName() const = 0;
  virtual bool run() = 0; // returns true on success
};
