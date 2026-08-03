#pragma once

#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state/kind.h"
#include "engine/state/kinds.h"
#include "engine/state/state.h"
#include <memory>
#include <set>

class WaitState : public State {
public:
  WaitState() {}

  const StateKind &kind() const override {
    return engine_state::Wait;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static const std::set<MessageKind> accept_list = std::set<MessageKind>{
      engine_msg::Restart,
      engine_msg::Quit,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    // do nothing
  }
};
