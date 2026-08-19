#pragma once

#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/blackjack.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/round_completed.h"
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
    for (size_t seat = 0; seat < table_->getSeatCount(); ++seat) {
      if (table_->isSeatOccupied(seat)) {
        table_->dealCardToSeat(seat, true);
      }
    }
    table_->dealCardToDealer(false);

    for (size_t seat = 0; seat < table_->getSeatCount(); ++seat) {
      if (table_->isSeatOccupied(seat)) {
        table_->dealCardToSeat(seat, true);
      }
    }
    table_->dealCardToDealer(true);

    table_->resetIndex();
    message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));

    if (table_->playerCanInsure()) {
      state_machine_->transition(game_state::Insurance);
      return;
    }

    bool has_natural = table_->checkDealerNatural() || table_->anyPlayerNatural();
    if (has_natural) {
      table_->setDealerHoleCardFaceUp();

      if (table_->pollHands()) {
        while (table_->dealerCanDraw()) {
          table_->dealCardToDealer(true);
        }
      }

      message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));
      resolveNaturals();
      message_sender_->sendMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
      state_machine_->transition(game_state::Start);
      return;
    }

    state_machine_->transition(game_state::PlayerTurn);
  }

private:
  void resolveNaturals() {
    table_->resetIndex();
    if (!table_->isSeatOccupied(table_->getSeatIndex())) {
      return;
    }

    do {
      if (!table_->checkDealerNatural() && !table_->checkPlayerNatural()) {
        continue;
      }

      const size_t seat_id = table_->getSeatIndex() + 1; // 1-based
      const size_t hand_id = table_->getHandIndex() + 1; // 1-based

      if (table_->checkDealerNatural() && table_->checkPlayerNatural()) {
        size_t payout = table_->getPlayerWager();
        message_sender_->sendMessage(PushMessage::to("Player", seat_id, hand_id, payout));
        table_->resolvePlayerHand();
        continue;
      }

      if (table_->checkDealerNatural()) {
        message_sender_->sendMessage(LoseMessage::to("Player", seat_id, hand_id, 0));
        table_->resolvePlayerHand();
        continue;
      }

      size_t wager = table_->getPlayerWager();
      size_t payout = wager + (wager * 3) / 2;
      message_sender_->sendMessage(BlackjackMessage::to("Player", seat_id, hand_id, payout));
      table_->resolvePlayerHand();
    } while (table_->nextHand());
  }

  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<Table> table_;
};
