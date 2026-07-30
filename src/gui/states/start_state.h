#pragma once

#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <set>

class GUIStartState : public State {
public:
  GUIStartState(const std::shared_ptr<MessageSender> &message_sender,
                const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  StateKind kind() const override {
    return StateKind::GUIStart;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::InsufficientFunds,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
  }

  void cashIn() {
  }

  void changeWager() {
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
