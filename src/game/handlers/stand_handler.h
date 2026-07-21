#pragma once

#include "bjlogger.h"
#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"
#include "table.h"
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
      state_machine_->transition("PlayerTurnState");
      return;
    }

    if (!table_->nextHand()) {
      state_machine_->transition("DealerTurnState");
    } else {
      state_machine_->transition("PlayerTurnState");
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
