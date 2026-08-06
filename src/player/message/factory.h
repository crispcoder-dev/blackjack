#pragma once

#include "bjlogger.h"
#include "cli/message/messages/to_player/cash_in.h"
#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/check_balance.h"
#include "cli/message/messages/to_player/choice.h"
#include "cli/message/messages/to_player/insurance.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/factory.h"
#include "engine/message/kind.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/restart.h"
#include "engine/message/messages/set_interface_phase.h"
#include "game/message/messages/to_player/blackjack.h"
#include "game/message/messages/to_player/bust.h"
#include "game/message/messages/to_player/game_choice.h"
#include "game/message/messages/to_player/hand_outcome.h"
#include "game/message/messages/to_player/insurance_offer.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/surrender.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/message/messages/to_player/wager_response.h"
#include "game/message/messages/to_player/win.h"
#include "player/message/kinds.h"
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
    // Engine
    if (kind == engine_msg::Quit) {
      return std::make_shared<QuitMessage>(recipient, body);
    } else if (kind == engine_msg::Restart) {
      return std::make_shared<RestartMessage>(recipient, body);
    } else if (kind == engine_msg::SetInterfacePhase) {
      return std::make_shared<SetInterfacePhaseMessage>(recipient, body);

      // From Interface (pi_msg)
    } else if (kind == pi_msg::CashIn) {
      return std::make_shared<CashInMessage>(recipient, body);
    } else if (kind == pi_msg::ChangeWager) {
      return std::make_shared<ChangeWagerMessage>(recipient, body);
    } else if (kind == pi_msg::CheckBalance) {
      return std::make_shared<CheckBalanceMessage>(recipient, body);
    } else if (kind == pi_msg::Choice) {
      return std::make_shared<ChoiceMessage>(recipient, body);
    } else if (kind == pi_msg::Insurance) {
      return std::make_shared<InsuranceMessage>(recipient, body);
    } else if (kind == pi_msg::Play) {
      return std::make_shared<PlayMessage>(recipient, body);

      // From Game (gp_msg)
    } else if (kind == gp_msg::HandOutcome) {
      return std::make_shared<HandOutcomeMessage>(recipient, body, kind);
    } else if (kind == gp_msg::InsuranceOffer) {
      return std::make_shared<InsuranceOfferMessage>(recipient, body);
    } else if (kind == gp_msg::InsuranceResult) {
      return std::make_shared<InsuranceResultMessage>(recipient, body);
    } else if (kind == gp_msg::Blackjack) {
      return std::make_shared<BlackjackMessage>(recipient, body);
    } else if (kind == gp_msg::Bust) {
      return std::make_shared<BustMessage>(recipient, body);
    } else if (kind == gp_msg::Choice) {
      return std::make_shared<GameChoiceMessage>(recipient, body);
    } else if (kind == gp_msg::Lose) {
      return std::make_shared<LoseMessage>(recipient, body);
    } else if (kind == gp_msg::Push) {
      return std::make_shared<PushMessage>(recipient, body);
    } else if (kind == gp_msg::Win) {
      return std::make_shared<WinMessage>(recipient, body);
    } else if (kind == gp_msg::GameSurrender) {
      return std::make_shared<GameSurrenderMessage>(recipient, body);
    } else if (kind == gp_msg::RoundCompleted) {
      return std::make_shared<GameRoundCompletedMessage>(recipient, body);
    } else if (kind == gp_msg::TableData) {
      return std::make_shared<TableDataMessage>(recipient, body);
    } else if (kind == gp_msg::WagerResponse) {
      return std::make_shared<WagerResponseMessage>(recipient, body);
    }

    logger.LOG(bjlogger::ERROR, "PlayerMessageFactory: unknown message kind");
    throw std::runtime_error("PlayerMessageFactory: unknown message kind");
  }
};
