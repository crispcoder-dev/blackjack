#pragma once

#include "bjlogger.h"
#include "engine/message/factory.h"
#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/restart.h"
#include "player/message/messages/to_interface/cash_in_response.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "player/message/messages/to_interface/display_balance.h"
#include "player/message/messages/to_interface/display_hand_result.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include "player/message/messages/to_interface/display_table.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/message/messages/to_interface/request_choice.h"
#include "player/message/messages/to_interface/request_insurance.h"
#include "player/message/messages/to_interface/round_completed.h"
#include <memory>
#include <stdexcept>

class GUIMessageFactory : public MessageFactory {
public:
  GUIMessageFactory() {}
  ~GUIMessageFactory() override {}
  std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) override {
    switch (kind) {
      case MessageKind::Quit: return std::make_shared<QuitMessage>(recipient, body);
      case MessageKind::Restart: return std::make_shared<RestartMessage>(recipient, body);
      case MessageKind::CashInResponse: return std::make_shared<CashInResponseMessage>(recipient, body);
      case MessageKind::ChangeWagerResponse: return std::make_shared<ChangeWagerResponseMessage>(recipient, body);
      case MessageKind::PlayerRoundCompleted: return std::make_shared<PlayerRoundCompletedMessage>(recipient, body);
      case MessageKind::DisplayBalance: return std::make_shared<DisplayBalanceMessage>(recipient, body);
      case MessageKind::DisplayHandResult: return std::make_shared<DisplayHandResultMessage>(recipient, body);
      case MessageKind::DisplayInsuranceResult: return std::make_shared<DisplayInsuranceResultMessage>(recipient, body);
      case MessageKind::DisplayTable: return std::make_shared<DisplayTableMessage>(recipient, body);
      case MessageKind::InsufficientFunds: return std::make_shared<InsufficientFundsMessage>(recipient, body);
      case MessageKind::PlayResponse: return std::make_shared<PlayResponseMessage>(recipient, body);
      case MessageKind::RequestChoice: return std::make_shared<RequestChoiceMessage>(recipient, body);
      case MessageKind::RequestInsurance: return std::make_shared<RequestInsuranceMessage>(recipient, body);
      default:
        logger.LOG(bjlogger::ERROR, "GUIMessageFactory:: unknown message kind");
        throw std::runtime_error("GUIMessageFactory:: unknown message kind");
    }
  }
};
