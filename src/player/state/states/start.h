#pragma once

#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state/state.h"
#include "game/message/kinds.h"
#include "player/message/kinds.h"
#include "player/state/kinds.h"
#include <memory>
#include <set>

class PlayerStartState : public State {
public:
  PlayerStartState() {}

  const StateKind &kind() const override {
    return player_state::Start;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
      engine_msg::SetInterfacePhase,
      pi_msg::Play,
      pi_msg::CashIn,
      pi_msg::ChangeWager,
      pi_msg::CheckBalance,
      gp_msg::WagerResponse,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}
};
