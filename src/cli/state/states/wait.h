#pragma once

#include "cli/message/kinds.h"
#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include <memory>
#include <set>

class CLIWaitState : public State {
public:
  CLIWaitState() {}

  const StateKind &kind() const override {
    return cli_state::Wait;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
      engine_msg::SetInterfacePhase,
      cli_msg::CashInResponse,
      cli_msg::ChangeWagerResponse,
      cli_msg::DisplayBalance,
      cli_msg::DisplayHandOutcome,
      cli_msg::DisplayTable,
      cli_msg::InsufficientFunds,
      cli_msg::PlayResponse,
      cli_msg::RequestChoice,
      cli_msg::RequestInsurance,
      cli_msg::RoundCompleted,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
