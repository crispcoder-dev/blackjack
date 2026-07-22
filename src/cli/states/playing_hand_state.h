#pragma once

#include "message.h"
#include "message_sender.h"
#include "state.h"
#include "state_kind.h"
#include "state_machine.h"
#include <memory>
#include <set>

class PlayingHandState : public State {
public:
  PlayingHandState(const std::shared_ptr<MessageSender> &message_sender,
                   const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  StateKind kind() const override {
    return StateKind::PlayingHand;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
      MessageKind::InsufficientFunds,
      MessageKind::DisplayTable,
      MessageKind::DisplayBalance,
      MessageKind::DisplayHandResult,
      MessageKind::DisplayInsuranceResult,
      MessageKind::RequestInput,
      MessageKind::CLIRoundCompleted,
      MessageKind::RequestInsurance,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {}

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
