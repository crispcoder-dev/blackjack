#pragma once

#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/blackjack.h"
#include "game/message/messages/to_player/bust.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/surrender.h"
#include "game/message/messages/to_player/win.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>
#include <string>

class ShowdownState : public State {
public:
  ShowdownState(const std::shared_ptr<MessageSender> &message_sender,
                const std::shared_ptr<StateMachine> &state_machine,
                const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  const StateKind &kind() const override {
    return game_state::Showdown;
  }

  void onEntry() override {

    table_->resetIndex();
    if (table_->isSeatOccupied(table_->getSeatIndex())) {
      do {
        if (table_->checkPlayerResolved()) {
          continue;
        }

        const size_t seat_id = table_->getSeatIndex() + 1; // 1-based
        const size_t hand_id = table_->getHandIndex() + 1; // 1-based

        if (table_->checkPlayerSurrendered()) {
          size_t wager = table_->getPlayerWager();
          size_t surrender_payout = (wager / 2);
          message_sender_->sendMessage(GameSurrenderMessage::to("Player", seat_id, hand_id, surrender_payout));
          continue;
        }

        if (table_->checkPlayerNatural() && !table_->checkDealerNatural()) {
          size_t wager = table_->getPlayerWager();
          size_t blackjack_payout = (wager + (wager * 3) / 2);
          message_sender_->sendMessage(BlackjackMessage::to("Player", seat_id, hand_id, blackjack_payout));
          continue;
        }

        if (table_->checkPlayerWin()) {
          size_t wager = table_->getPlayerWager();
          size_t payout = (wager + wager);
          message_sender_->sendMessage(WinMessage::to("Player", seat_id, hand_id, payout));
          continue;
        }

        if (table_->checkPlayerPush() || (table_->checkPlayerNatural() && table_->checkDealerNatural())) {
          size_t wager = table_->getPlayerWager();
          size_t payout = wager;
          message_sender_->sendMessage(PushMessage::to("Player", seat_id, hand_id, payout));
          continue;
        }

        if (table_->checkPlayerBust()) {
          message_sender_->sendMessage(BustMessage::to("Player", seat_id, hand_id, 0));
          continue;
        }

        // Player must have lost
        message_sender_->sendMessage(LoseMessage::to("Player", seat_id, hand_id, 0));
      } while (table_->nextHand());
    }

    message_sender_->sendMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
    state_machine_->transition(game_state::Start);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
