#pragma once
#include "engine/console/input_handler.h"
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

  /**
   * Passes a line to the current handler. With no handler set the line is
   * dropped on purpose: input typed while the subsystem is waiting for a
   * reply must not be kept and acted on later, so a user cannot queue up
   * actions by accident.
   */
  void submitLine(const std::string &line) {
    if (current_) {
      current_->handleLine(line);
    }
  }

private:
  std::shared_ptr<ConsoleInputHandler> current_;
};
