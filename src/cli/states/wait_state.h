#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <set>
#include <string>

class WaitState : public State {
public:
  WaitState() {}

  std::string getName() const override {
    return "WaitState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::ChangeWagerResponse,
      MessageKind::CashInResponse,
      MessageKind::PlayResponse,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
