#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state/kinds.h"
#include "engine/state_machine.h"
#include "game/table.h"
#include <memory>
#include <string>

class GameQuitHandler : public MessageHandler {
public:
  GameQuitHandler(const std::shared_ptr<MessageSender> &sender,
                  const std::shared_ptr<StateMachine> &state_machine,
                  const std::shared_ptr<Table> &table) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "GameQuitHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    table_->reset();
    state_machine_->transition(engine_state::Quit);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
