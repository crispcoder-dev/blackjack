#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"

class CLIRoundCompletedHandler : public MessageHandler {
public:
  CLIRoundCompletedHandler(std::shared_ptr<MessageSender> sender,
                           std::shared_ptr<StateMachine> state_machine) {
    setName("CLIRoundCompletedHandler");
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  void handle(Message msg) { state_machine_->transition("CLIStartState"); }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
