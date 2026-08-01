#pragma once

#include "cli/handlers/console/menu_console_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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

  StateKind kind() const override {
    return StateKind::CLIStart;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::CashInResponse,
      MessageKind::ChangeWagerResponse,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
      MessageKind::DisplayInsuranceResult,
      MessageKind::DisplayTable,
      MessageKind::InsufficientFunds,
      MessageKind::PlayResponse,
      MessageKind::RequestChoice,
      MessageKind::RequestInsurance,
      MessageKind::PlayerRoundCompleted,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    auto handler = std::make_shared<MenuConsoleInputHandler>(sender_, router_);
    router_->setHandler(handler);
    state_machine_->transition(StateKind::CLIWait);
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
