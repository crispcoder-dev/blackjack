#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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
    state_machine_->transition(StateKind::CLIStart);
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
};
