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
    do {
      if (table_->checkPlayerSurrendered()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t surrender_payout = (wager / 2);
        message_sender_->sendMessage(std::make_shared<GameSurrenderMessage>("Player", std::to_string(surrender_payout)));
        continue;
      }

      if (table_->checkPlayerNatural() && !table_->checkDealerNatural()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t blackjack_payout = wager + (wager * 3) / 2;
        message_sender_->sendMessage(std::make_shared<BlackjackMessage>("Player", std::to_string(blackjack_payout)));
        continue;
      }

      if (table_->checkPlayerWin()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t payout = wager + wager;
        message_sender_->sendMessage(std::make_shared<WinMessage>("Player", std::to_string(payout)));
        continue;
      }

      if (table_->checkPlayerPush() || (table_->checkPlayerNatural() && table_->checkDealerNatural())) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t payout = wager;
        message_sender_->sendMessage(std::make_shared<PushMessage>("Player", std::to_string(payout)));
        continue;
      }

      if (table_->checkPlayerBust()) {
        message_sender_->sendMessage(std::make_shared<BustMessage>("Player", "0"));
        continue;
      }

      // Player must have lost
      message_sender_->sendMessage(std::make_shared<LoseMessage>("Player", "0"));
    } while (table_->nextHand());

    message_sender_->sendMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
    state_machine_->transition(game_state::Start);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
