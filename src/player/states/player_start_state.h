#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <set>
#include <string>

class PlayerStartState : public State {
public:
  PlayerStartState() {}

  std::string getName() const override {
    return "PlayerStartState";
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
