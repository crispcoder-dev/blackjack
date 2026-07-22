#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_kind.h"
#include "state_machine.h"
#include "table.h"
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
    state_machine_->transition(StateKind::GameStart);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
