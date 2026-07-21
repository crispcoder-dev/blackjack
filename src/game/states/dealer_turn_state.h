#pragma once

#include "game/messages/to_player/table_data_message.h"
#include "message_sender.h"
#include "state.h"
#include "state_machine.h"
#include "table.h"

class DealerTurnState : public State {
public:
  DealerTurnState(const std::shared_ptr<MessageSender> &message_sender,
                  const std::shared_ptr<StateMachine> &state_machine,
                  const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "DealerTurnState";
  }

  void onEntry() override {
    table_->setDealerHoleCardFaceUp();

    if (table_->pollHands()) {
      while (table_->dealerCanDraw()) {
        table_->dealCardToDealer(true);
      }
    }

    TableDataMessage table_data_msg("Player", table_->encode());
    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));

    state_machine_->transition("ShowdownState");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
