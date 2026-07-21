#pragma once

#include "bjlogger.h"
#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"
#include "table.h"
#include <memory>
#include <string>

class SurrenderHandler : public MessageHandler {
public:
  SurrenderHandler(const std::shared_ptr<MessageSender> &message_sender,
                   const std::shared_ptr<StateMachine> &state_machine,
                   const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "SurrenderHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!table_->playerCanSurrender()) {
      logger.LOG(bjlogger::LOG_LEVEL::ERROR, "Game::SurrenderHandler: surrender not allowed in current state.");
      state_machine_->transition("PlayerTurnState");
      return;
    }

    table_->surrenderPlayerHand();
    if (table_->nextHand()) {
      state_machine_->transition("PlayerTurnState");
    } else {
      state_machine_->transition("DealerTurnState");
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
