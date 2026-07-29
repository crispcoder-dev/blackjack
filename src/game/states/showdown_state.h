#pragma once

#include "game/messages/to_player/player_blackjack_message.h"
#include "game/messages/to_player/player_bust_message.h"
#include "game/messages/to_player/player_lose_message.h"
#include "game/messages/to_player/player_push_message.h"
#include "game/messages/to_player/player_surrender_message.h"
#include "game/messages/to_player/player_win_message.h"
#include "game/messages/to_player/round_completed_message.h"
#include "game/table.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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

  StateKind kind() const override {
    return StateKind::Showdown;
  }

  void onEntry() override {
    table_->resetIndex();
    do {
      if (table_->checkPlayerSurrendered()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t surrender_payout = (wager / 2);
        message_sender_->sendMessage(std::make_shared<PlayerSurrenderMessage>("Player", std::to_string(surrender_payout)));
        continue;
      }

      if (table_->checkPlayerNatural() && !table_->checkDealerNatural()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t blackjack_payout = wager + (wager * 3) / 2;
        message_sender_->sendMessage(std::make_shared<PlayerBlackjackMessage>("Player", std::to_string(blackjack_payout)));
        continue;
      }

      if (table_->checkPlayerWin()) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t payout = wager + wager;
        message_sender_->sendMessage(std::make_shared<PlayerWinMessage>("Player", std::to_string(payout)));
        continue;
      }

      if (table_->checkPlayerPush() || (table_->checkPlayerNatural() && table_->checkDealerNatural())) {
        uint32_t wager = table_->getPlayerWager();
        uint32_t payout = wager;
        message_sender_->sendMessage(std::make_shared<PlayerPushMessage>("Player", std::to_string(payout)));
        continue;
      }

      if (table_->checkPlayerBust()) {
        message_sender_->sendMessage(std::make_shared<PlayerBustMessage>("Player", "0"));
        continue;
      }

      // Player must have lost
      message_sender_->sendMessage(std::make_shared<PlayerLoseMessage>("Player", "0"));
    } while (table_->nextHand());

    message_sender_->sendMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
    state_machine_->transition(StateKind::GameStart);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
