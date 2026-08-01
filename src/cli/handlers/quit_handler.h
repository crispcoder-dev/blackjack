#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class QuitHandler : public MessageHandler {
public:
  QuitHandler(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "QuitHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(StateKind::Quit);
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
};
