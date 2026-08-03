#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>
#include <string>

class StandHandler : public MessageHandler {
public:
  StandHandler(const std::shared_ptr<MessageSender> &sender,
               const std::shared_ptr<StateMachine> &state_machine,
               const std::shared_ptr<Table> &table) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "StandHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!table_->playerCanStand()) {
      logger.LOG(bjlogger::ERROR, "Game::StandHandler: stand not allowed in current state.");
      state_machine_->transition(game_state::PlayerTurn);
      return;
    }

    if (!table_->nextHand()) {
      state_machine_->transition(game_state::DealerTurn);
      return;
    }

    state_machine_->transition(game_state::PlayerTurn);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
