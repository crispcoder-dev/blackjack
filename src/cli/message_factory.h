#pragma once

#include "bjlogger.h"
#include "player/messages/to_interface/cash_in_response_message.h"
#include "player/messages/to_interface/change_wager_response_message.h"
#include "player/messages/to_interface/display_balance_message.h"
#include "player/messages/to_interface/display_hand_result_message.h"
#include "player/messages/to_interface/display_insurance_result_message.h"
#include "player/messages/to_interface/display_table_message.h"
#include "player/messages/to_interface/insufficient_funds_message.h"
#include "player/messages/to_interface/play_response_message.h"
#include "player/messages/to_interface/request_choice_message.h"
#include "player/messages/to_interface/request_insurance_message.h"
#include "player/messages/to_interface/round_completed_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_kind.h"
#include "subsystem/message/quit_message.h"
#include "subsystem/message/restart_message.h"
#include "subsystem/message/set_interface_phase_message.h"
#include <memory>
#include <stdexcept>

class CLIMessageFactory : public MessageFactory {
public:
  CLIMessageFactory() {}
  ~CLIMessageFactory() override {}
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
      case MessageKind::SetInterfacePhase: return std::make_shared<SetInterfacePhaseMessage>(recipient, body);
      default:
        logger.LOG(bjlogger::ERROR, "CLIMessageFactory: unknown message kind");
        throw std::runtime_error("CLIMessageFactory: unknown message kind");
    }
  }
};
