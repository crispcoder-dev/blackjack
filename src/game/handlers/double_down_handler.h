#pragma once

#include "bjlogger.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/table.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class DoubleDownHandler : public MessageHandler {
public:
  DoubleDownHandler(const std::shared_ptr<MessageSender> &message_sender,
                    const std::shared_ptr<StateMachine> &state_machine,
                    const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "DoubleDownHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!table_->playerCanDoubleDown()) {
      logger.LOG(bjlogger::ERROR, "Game::DoubleDownHandler: double down not allowed in current state.");
      state_machine_->transition(StateKind::PlayerTurn);
      return;
    }

    table_->setPlayerWager(table_->getPlayerWager() * 2);
    table_->dealCardToPlayer(true);
    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));

    if (table_->nextHand()) {
      state_machine_->transition(StateKind::PlayerTurn);
      return;
    }

    state_machine_->transition(StateKind::DealerTurn);
  }

private:
  std::shared_ptr<MessageSender>
      message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
