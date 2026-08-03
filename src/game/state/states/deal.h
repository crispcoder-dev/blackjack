#pragma once

#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>

class DealState : public State {
public:
  DealState(const std::shared_ptr<MessageSender> &message_sender,
            const std::shared_ptr<StateMachine> &state_machine,
            const std::shared_ptr<Table> &table) {
    state_machine_ = state_machine;
    message_sender_ = message_sender;
    table_ = table;
  }

  const StateKind &kind() const override {
    return game_state::Deal;
  }

  void onEntry() override {
    table_->dealCardToPlayer(true);
    table_->dealCardToDealer(false);
    table_->dealCardToPlayer(true);
    table_->dealCardToDealer(true);

    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));

    if (table_->playerCanInsure()) {
      state_machine_->transition(game_state::Insurance);
      return;
    }

    if (table_->checkPlayerNatural() || table_->checkDealerNatural()) {
      state_machine_->transition(game_state::DealerTurn);
      return;
    }

    state_machine_->transition(game_state::PlayerTurn);
  }

private:
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<Table> table_;
};
