#pragma once

#include "cli/message/kinds.h"
#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state/state.h"
#include <memory>
#include <set>

class CLIPlayState : public State {
public:
  CLIPlayState(const std::shared_ptr<MessageSender> &sender)
      : sender_(sender) {}

  const StateKind &kind() const override {
    return cli_state::Play;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
      engine_msg::SetInterfacePhase,
      cli_msg::InsufficientFunds,
      cli_msg::DisplayTable,
      cli_msg::DisplayBalance,
      cli_msg::DisplayHandOutcome,
      cli_msg::DisplayInsuranceResult,
      cli_msg::RequestChoice,
      cli_msg::RoundCompleted,
      cli_msg::RequestInsurance,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}

private:
  std::shared_ptr<MessageSender> sender_;
};
