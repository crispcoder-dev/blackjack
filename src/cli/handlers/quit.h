#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/state/kinds.h"
#include "engine/state_machine.h"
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
    state_machine_->transition(engine_state::Quit);
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
};
