#pragma once

#include <string>

class ConsoleInputHandler {
public:
  virtual ~ConsoleInputHandler() {}
  virtual void prompt() = 0;
  virtual void handleLine(const std::string &input) = 0;
};
