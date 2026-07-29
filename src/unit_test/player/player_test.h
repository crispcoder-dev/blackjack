#pragma once

#include <string>

class PlayerTest {
public:
  virtual ~PlayerTest() {}
  virtual std::string getName() const = 0;
  virtual bool run() = 0; // returns true on success
};
