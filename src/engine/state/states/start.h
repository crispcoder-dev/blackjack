#pragma once

#include "engine/message/kinds.h"
#include "engine/message/sender.h"
#include "engine/state/kinds.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include <memory>
#include <set>

class StartState : public State {
public:
  StartState(const std::shared_ptr<MessageSender> &sender,
             const std::shared_ptr<StateMachine> &state_machine) {
    sender_ = sender;
    state_machine_ = state_machine;
  }

  const StateKind &kind() const override {
    return engine_state::Start;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static const std::set<MessageKind> accept_list = std::set<MessageKind>{
      engine_msg::Quit,
      engine_msg::Restart,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    // do nothing
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
