#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"
#include <iostream>

class InsufficientFundsHandler : public MessageHandler {
public:
  InsufficientFundsHandler(std::shared_ptr<MessageSender> sender,
                           std::shared_ptr<StateMachine> state_machine) {
    setName("InsufficientFundsHandler");
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  void handle(Message msg) { std::cout << msg.getBody() << std::endl; }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
