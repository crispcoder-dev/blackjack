#pragma once

#include "game/messages/to_player/table_data_message.h"
#include "game/table.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>

class DealerTurnState : public State {
public:
  DealerTurnState(const std::shared_ptr<MessageSender> &message_sender,
                  const std::shared_ptr<StateMachine> &state_machine,
                  const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  StateKind kind() const override {
    return StateKind::DealerTurn;
  }

  void onEntry() override {
    table_->setDealerHoleCardFaceUp();

    if (table_->pollHands()) {
      while (table_->dealerCanDraw()) {
        table_->dealCardToDealer(true);
      }
    }

    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));
    state_machine_->transition(StateKind::Showdown);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
