#pragma once

#include "game/table.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class GameRestartHandler : public MessageHandler {
public:
  GameRestartHandler(const std::shared_ptr<MessageSender> &sender,
                     const std::shared_ptr<StateMachine> &state_machine,
                     const std::shared_ptr<Table> &table) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "GameRestartHandler";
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
