#pragma once

#include "cli/state/kinds.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/state_machine.h"
#include <memory>
#include <string>

class RestartHandler : public MessageHandler {
public:
  RestartHandler(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "RestartHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(cli_state::Start);
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
};
