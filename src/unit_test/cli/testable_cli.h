#pragma once

#include "cli/cli.h"
#include <string>

class TestableCLI : public CLI {
public:
  using CLI::CLI;

  void submitLine(const std::string &line) {
    router_->submitLine(line);
  }

  const std::shared_ptr<StateMachine> &stateMachine() const {
    return state_machine_;
  }
};
