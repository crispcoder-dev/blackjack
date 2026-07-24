#pragma once

#include <string>

class GameTest {
public:
  virtual ~GameTest() {}
  virtual std::string getName() const = 0;
  virtual bool run() = 0; // returns true on success
};
