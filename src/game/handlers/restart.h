#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "game/state/kinds.h"
#include "game/table.h"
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
    state_machine_->transition(game_state::Start);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
