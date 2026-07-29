#pragma once

#include "bjlogger.h"
#include "cli/messages/quit_message.h"
#include "cli/messages/restart_message.h"
#include "cli/messages/to_player/cash_in_message.h"
#include "cli/messages/to_player/change_wager_message.h"
#include "cli/messages/to_player/check_balance_message.h"
#include "cli/messages/to_player/input_message.h"
#include "cli/messages/to_player/insurance_message.h"
#include "cli/messages/to_player/play_hand_message.h"
#include "game/messages/to_player/hand_result_message.h"
#include "game/messages/to_player/insurance_offer_message.h"
#include "game/messages/to_player/insurance_result_message.h"
#include "game/messages/to_player/player_blackjack_message.h"
#include "game/messages/to_player/player_bust_message.h"
#include "game/messages/to_player/player_choice_message.h"
#include "game/messages/to_player/player_lose_message.h"
#include "game/messages/to_player/player_push_message.h"
#include "game/messages/to_player/player_surrender_message.h"
#include "game/messages/to_player/player_win_message.h"
#include "game/messages/to_player/round_completed_message.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/messages/to_player/wager_response_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_kind.h"
#include <memory>
#include <stdexcept>

class PlayerMessageFactory : public MessageFactory {
public:
  PlayerMessageFactory() {}
  ~PlayerMessageFactory() override {}
  std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) override {
    switch (kind) {
      case MessageKind::Quit: return std::make_shared<QuitMessage>(recipient, body);
      case MessageKind::Restart: return std::make_shared<RestartMessage>(recipient, body);
      case MessageKind::CashIn: return std::make_shared<CashInMessage>(recipient, body);
      case MessageKind::ChangeWager: return std::make_shared<ChangeWagerMessage>(recipient, body);
      case MessageKind::CheckBalance: return std::make_shared<CheckBalanceMessage>(recipient, body);
      case MessageKind::Input: return std::make_shared<InputMessage>(recipient, body);
      case MessageKind::Insurance: return std::make_shared<InsuranceMessage>(recipient, body);
      case MessageKind::PlayHand: return std::make_shared<PlayHandMessage>(recipient, body);
      case MessageKind::HandResult: return std::make_shared<HandResultMessage>(recipient, body);
      case MessageKind::InsuranceOffer: return std::make_shared<InsuranceOfferMessage>(recipient, body);
      case MessageKind::InsuranceResult: return std::make_shared<InsuranceResultMessage>(recipient, body);
      case MessageKind::PlayerBlackjack: return std::make_shared<PlayerBlackjackMessage>(recipient, body);
      case MessageKind::PlayerBust: return std::make_shared<PlayerBustMessage>(recipient, body);
      case MessageKind::PlayerChoice: return std::make_shared<PlayerChoiceMessage>(recipient, body);
      case MessageKind::PlayerLose: return std::make_shared<PlayerLoseMessage>(recipient, body);
      case MessageKind::PlayerPush: return std::make_shared<PlayerPushMessage>(recipient, body);
      case MessageKind::PlayerSurrender: return std::make_shared<PlayerSurrenderMessage>(recipient, body);
      case MessageKind::PlayerWin: return std::make_shared<PlayerWinMessage>(recipient, body);
      case MessageKind::RoundCompleted: return std::make_shared<RoundCompletedMessage>(recipient, body);
      case MessageKind::TableData: return std::make_shared<TableDataMessage>(recipient, body);
      case MessageKind::WagerResponse: return std::make_shared<WagerResponseMessage>(recipient, body);
      default:
        logger.LOG(bjlogger::ERROR, "PlayerMessageFactory:: unknown message kind");
        throw std::runtime_error("PlayerMessageFactory:: unknown message kind");
    }
  }
};
