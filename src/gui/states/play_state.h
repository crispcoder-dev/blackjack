#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <set>

class GUIPlayState : public State {
public:
  GUIPlayState(const std::shared_ptr<MessageSender> &message_sender,
               const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  StateKind kind() const override {
    return StateKind::GUIPlay;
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

  void onEntry() override {
    logger.LOG(bjlogger::INFO, "GUI entering playing hand state.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
