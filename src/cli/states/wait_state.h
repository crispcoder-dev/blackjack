#pragma once

#include "subsystem/message/message.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state/wait_state.h"
#include <memory>
#include <set>

class CLIWaitState : public WaitState {
public:
  CLIWaitState() {}

  StateKind kind() const override {
    return StateKind::CLIWait;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::CashInResponse,
      MessageKind::ChangeWagerResponse,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
      MessageKind::DisplayTable,
      MessageKind::InsufficientFunds,
      MessageKind::PlayResponse,
      MessageKind::RequestChoice,
      MessageKind::RequestInsurance,
      MessageKind::PlayerRoundCompleted,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
