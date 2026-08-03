#pragma once

#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "game/message/kinds.h"
#include "player/message/kinds.h"
#include "player/state/kinds.h"
#include <memory>
#include <set>

class PlayerPlayState : public State {
public:
  PlayerPlayState() {}

  const StateKind &kind() const override {
    return player_state::Play;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
      gp_msg::RoundCompleted,
      gp_msg::Win,
      gp_msg::Lose,
      gp_msg::Bust,
      gp_msg::Push,
      gp_msg::GameSurrender,
      gp_msg::Blackjack,
      gp_msg::Choice,
      gp_msg::InsuranceOffer,
      gp_msg::InsuranceResponse,
      gp_msg::InsuranceResult,
      gp_msg::TableData,
      pi_msg::Choice,
      pi_msg::Insurance,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
