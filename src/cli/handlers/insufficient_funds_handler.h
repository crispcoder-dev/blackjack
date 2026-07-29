#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <iostream>
#include <memory>
#include <string>

class InsufficientFundsHandler : public MessageHandler {
public:
  InsufficientFundsHandler(const std::shared_ptr<MessageSender> &sender,
                           const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "InsufficientFundsHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << msg->getBody() << "\n";
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
