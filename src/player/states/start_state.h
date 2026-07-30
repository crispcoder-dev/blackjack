#pragma once

#include "subsystem/message/message.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include <memory>
#include <set>

class PlayerStartState : public State {
public:
  PlayerStartState() {}

  StateKind kind() const override {
    return StateKind::PlayerStart;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::PlayHand,
      MessageKind::CashIn,
      MessageKind::ChangeWager,
      MessageKind::CheckBalance,
      MessageKind::WagerResponse,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
