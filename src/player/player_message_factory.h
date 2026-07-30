#pragma once

#include "bjlogger.h"
#include "cli/messages/to_player/cash_in_message.h"
#include "cli/messages/to_player/change_wager_message.h"
#include "cli/messages/to_player/check_balance_message.h"
#include "cli/messages/to_player/input_message.h"
#include "cli/messages/to_player/insurance_message.h"
#include "cli/messages/to_player/play_hand_message.h"
#include "game/messages/to_player/blackjack_message.h"
#include "game/messages/to_player/bust_message.h"
#include "game/messages/to_player/hand_result_message.h"
#include "game/messages/to_player/insurance_offer_message.h"
#include "game/messages/to_player/insurance_result_message.h"
#include "game/messages/to_player/lose_message.h"
#include "game/messages/to_player/player_choice_message.h"
#include "game/messages/to_player/push_message.h"
#include "game/messages/to_player/round_completed_message.h"
#include "game/messages/to_player/surrender_message.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/messages/to_player/wager_response_message.h"
#include "game/messages/to_player/win_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/quit_message.h"
#include "subsystem/message/restart_message.h"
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
      case MessageKind::Blackjack: return std::make_shared<BlackjackMessage>(recipient, body);
      case MessageKind::Bust: return std::make_shared<BustMessage>(recipient, body);
      case MessageKind::PlayerChoice: return std::make_shared<PlayerChoiceMessage>(recipient, body);
      case MessageKind::Lose: return std::make_shared<LoseMessage>(recipient, body);
      case MessageKind::Push: return std::make_shared<PushMessage>(recipient, body);
      case MessageKind::Win: return std::make_shared<WinMessage>(recipient, body);
      case MessageKind::GameSurrender: return std::make_shared<GameSurrenderMessage>(recipient, body);
      case MessageKind::GameRoundCompleted: return std::make_shared<GameRoundCompletedMessage>(recipient, body);
      case MessageKind::TableData: return std::make_shared<TableDataMessage>(recipient, body);
      case MessageKind::WagerResponse: return std::make_shared<WagerResponseMessage>(recipient, body);
      default:
        logger.LOG(bjlogger::ERROR, "PlayerMessageFactory:: unknown message kind");
        throw std::runtime_error("PlayerMessageFactory:: unknown message kind");
    }
  }
};
