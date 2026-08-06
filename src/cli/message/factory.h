#pragma once

#include "bjlogger.h"
#include "cli/message/kinds.h"
#include "engine/message/factory.h"
#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/restart.h"
#include "engine/message/messages/set_interface_phase.h"
#include "player/message/messages/to_interface/cash_in_response.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "player/message/messages/to_interface/display_balance.h"
#include "player/message/messages/to_interface/display_hand_outcome.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include "player/message/messages/to_interface/display_table.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/message/messages/to_interface/request_choice.h"
#include "player/message/messages/to_interface/request_insurance.h"
#include "player/message/messages/to_interface/round_completed.h"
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
    if (kind == engine_msg::Quit) {
      return std::make_shared<QuitMessage>(recipient, body);
    } else if (kind == engine_msg::Restart) {
      return std::make_shared<RestartMessage>(recipient, body);
    } else if (kind == engine_msg::SetInterfacePhase) {
      return std::make_shared<SetInterfacePhaseMessage>(recipient, body);
    } else if (kind == cli_msg::CashInResponse) {
      return std::make_shared<CashInResponseMessage>(recipient, body);
    } else if (kind == cli_msg::ChangeWagerResponse) {
      return std::make_shared<ChangeWagerResponseMessage>(recipient, body);
    } else if (kind == cli_msg::DisplayBalance) {
      return std::make_shared<DisplayBalanceMessage>(recipient, body);
    } else if (kind == cli_msg::DisplayHandOutcome) {
      return std::make_shared<DisplayHandOutcomeMessage>(recipient, body);
    } else if (kind == cli_msg::DisplayInsuranceResult) {
      return std::make_shared<DisplayInsuranceResultMessage>(recipient, body);
    } else if (kind == cli_msg::DisplayTable) {
      return std::make_shared<DisplayTableMessage>(recipient, body);
    } else if (kind == cli_msg::InsufficientFunds) {
      return std::make_shared<InsufficientFundsMessage>(recipient, body);
    } else if (kind == cli_msg::PlayResponse) {
      return std::make_shared<PlayResponseMessage>(recipient, body);
    } else if (kind == cli_msg::RequestChoice) {
      return std::make_shared<RequestChoiceMessage>(recipient, body);
    } else if (kind == cli_msg::RequestInsurance) {
      return std::make_shared<RequestInsuranceMessage>(recipient, body);
    } else if (kind == cli_msg::RoundCompleted) {
      return std::make_shared<PlayerRoundCompletedMessage>(recipient, body);
    }
    logger.LOG(bjlogger::ERROR, "CLIMessageFactory: unknown message kind" + std::string(kind.name()));
    throw std::runtime_error("CLIMessageFactory: unknown message kind" + std::string(kind.name()));
  }
};
