#pragma once

#include "subsystem/message/message.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include <memory>
#include <set>

class PlayerPlayState : public State {
public:
  PlayerPlayState() {}

  StateKind kind() const override {
    return StateKind::PlayerPlay;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::GameRoundCompleted,
      MessageKind::Win,
      MessageKind::Lose,
      MessageKind::Bust,
      MessageKind::Push,
      MessageKind::GameSurrender,
      MessageKind::Blackjack,
      MessageKind::GameChoice, // from game
      MessageKind::InsuranceOffer,
      MessageKind::Insurance,
      MessageKind::InsuranceResult,
      MessageKind::Choice, // from interface
      MessageKind::TableData,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
