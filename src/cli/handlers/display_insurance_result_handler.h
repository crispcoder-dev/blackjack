#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayInsuranceResultHandler : public MessageHandler {
public:
  DisplayInsuranceResultHandler(const std::shared_ptr<MessageSender> &sender,
                                const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "DisplayHandResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Win") {
      std::cout << "Insurance Bet Wins!\n";
      return;
    }

    if (msg->getBody() == "Lose") {
      std::cout << "Insurance Bet Loses.\n";
      return;
    }

    logger.LOG(bjlogger::ERROR, "CLI::DisplayInsuranceResultHandler: received bad message.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
