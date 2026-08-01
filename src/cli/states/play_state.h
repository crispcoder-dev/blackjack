#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include <memory>
#include <set>

class CLIPlayState : public State {
public:
  CLIPlayState(const std::shared_ptr<MessageSender> &sender)
      : sender_(sender) {}

  StateKind kind() const override {
    return StateKind::CLIPlay;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::InsufficientFunds,
      MessageKind::DisplayTable,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
      MessageKind::DisplayInsuranceResult,
      MessageKind::RequestChoice,
      MessageKind::PlayerRoundCompleted,
      MessageKind::RequestInsurance,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}

private:
  std::shared_ptr<MessageSender> sender_;
};
