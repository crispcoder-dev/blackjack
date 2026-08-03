#pragma once

#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/state/kinds.h"
#include "game/table.h"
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

  const StateKind &kind() const override {
    return game_state::DealerTurn;
  }

  void onEntry() override {
    table_->setDealerHoleCardFaceUp();

    if (table_->pollHands()) {
      while (table_->dealerCanDraw()) {
        table_->dealCardToDealer(true);
      }
    }

    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));
    state_machine_->transition(game_state::Showdown);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
