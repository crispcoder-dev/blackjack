#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <set>
#include <string>

class PlayState : public State {
public:
  PlayState() {}

  std::string getName() const override {
    return "PlayState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::RoundCompleted,
      MessageKind::PlayerWin,
      MessageKind::PlayerLose,
      MessageKind::PlayerBust,
      MessageKind::PlayerPush,
      MessageKind::PlayerSurrender,
      MessageKind::PlayerBlackjack,
      MessageKind::PlayerChoice,
      MessageKind::InsuranceOffer,
      MessageKind::Insurance,
      MessageKind::InsuranceResult,
      MessageKind::Input,
      MessageKind::TableData,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
