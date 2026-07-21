#pragma once

#include "message.h"
#include "message_sender.h"
#include "state.h"
#include "state_machine.h"
#include <memory>

class PlayingHandState : public State {
public:
  PlayingHandState(const std::shared_ptr<MessageSender> &message_sender,
                   const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayingHandState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "QuitMessage" || name == "RestartMessage" ||
           name == "InsufficientFundsMessage" ||
           name == "DisplayTableMessage" || name == "DisplayBalanceMessage" ||
           name == "DisplayHandResultMessage" ||
           name == "DisplayInsuranceResultMessage" ||
           name == "RequestInputMessage" ||
           name == "CLIRoundCompletedMessage" ||
           name == "RequestInsuranceMessage";
  }

  void onEntry() override {}

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
