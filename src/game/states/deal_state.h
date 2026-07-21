#pragma once

#include "game/messages/to_player/table_data_message.h"
#include "message_sender.h"
#include "state.h"
#include "state_machine.h"
#include "table.h"
#include <memory>
#include <string>

class DealState : public State {
public:
  DealState(const std::shared_ptr<MessageSender> &message_sender,
            const std::shared_ptr<StateMachine> &state_machine,
            const std::shared_ptr<Table> &table) {
    state_machine_ = state_machine;
    message_sender_ = message_sender;
    table_ = table;
  }

  std::string getName() const override {
    return "DealState";
  }

  void onEntry() override {
    table_->dealCardToPlayer(true);
    table_->dealCardToDealer(false);
    table_->dealCardToPlayer(true);
    table_->dealCardToDealer(true);

    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));

    if (table_->playerCanInsure()) {
      state_machine_->transition("InsuranceState");
    } else if (table_->checkPlayerNatural() || table_->checkDealerNatural()) {
      state_machine_->transition("DealerTurnState");
    } else {
      state_machine_->transition("PlayerTurnState");
    }
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<Table> table_;
};
