#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_kind.h"
#include "state_machine.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayBalanceHandler : public MessageHandler {
public:
  DisplayBalanceHandler(const std::shared_ptr<MessageSender> &sender,
                        const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "DisplayBalanceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << "Balance is " << msg->getBody() << "\n";
    state_machine_->transition(StateKind::CLIStart);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
