#pragma once

#include "cli/handlers/console/menu.h"
#include "cli/message/kinds.h"
#include "cli/state/kinds.h"
#include "engine/console/input_router.h"
#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "utils.h"
#include <memory>
#include <set>

class CLIStartState : public State {
public:
  CLIStartState(const std::shared_ptr<MessageSender> &sender,
                const std::shared_ptr<StateMachine> &state_machine,
                const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(sender),
        state_machine_(state_machine),
        router_(router) {}

  const StateKind &kind() const override {
    return cli_state::Start;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
      engine_msg::SetInterfacePhase,
      cli_msg::CashInResponse,
      cli_msg::ChangeWagerResponse,
      cli_msg::DisplayBalance,
      cli_msg::DisplayHandResult,
      cli_msg::DisplayInsuranceResult,
      cli_msg::DisplayTable,
      cli_msg::InsufficientFunds,
      cli_msg::PlayResponse,
      cli_msg::RequestChoice,
      cli_msg::RequestInsurance,
      cli_msg::RoundCompleted,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    auto handler = std::make_shared<MenuConsoleInputHandler>(sender_, router_);
    router_->setHandler(handler);
    state_machine_->transition(cli_state::Wait);
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
