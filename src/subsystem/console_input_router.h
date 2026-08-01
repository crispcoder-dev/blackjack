#pragma once
#include "subsystem/console_input_handler.h"
#include <memory>

class ConsoleInputRouter {
public:
  ConsoleInputRouter() {
  }

  void setHandler(const std::shared_ptr<ConsoleInputHandler> &handler) {
    current_ = handler;
    current_->prompt();
  }

  void clearHandler() {
    current_ = nullptr;
  }

  void submitLine(const std::string &line) {
    if (current_) {
      current_->handleLine(line);
    }
  }

private:
  std::shared_ptr<ConsoleInputHandler> current_;
};
