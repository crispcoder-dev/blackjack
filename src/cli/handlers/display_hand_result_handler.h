#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayHandResultHandler : public MessageHandler {
public:
  DisplayHandResultHandler(const std::shared_ptr<MessageSender> &sender,
                           const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "DisplayHandResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << msg->getBody() << "\n";
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
