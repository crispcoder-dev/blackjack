#pragma once

#include "cli/messages/to_player/insurance_message.h"
#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_machine.h"
#include "utils.h"
#include <iostream>
#include <memory>
#include <string>

class RequestInsuranceHandler : public MessageHandler {
public:
  RequestInsuranceHandler(const std::shared_ptr<MessageSender> &sender,
                          const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "RequestInsuranceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    while (true) {
      std::cout << "Insurance?: <Yes> <No>\n";
      std::string input = "";
      Utils::receiveInput(input);
      if (input == "yes") {
        message_sender_->sendMessage(std::make_shared<InsuranceMessage>("Player", "Accepted"));
        break;
      } else if (input == "no") {
        message_sender_->sendMessage(std::make_shared<InsuranceMessage>("Player", "Rejected"));
        break;
      } else {
        std::cout << "Invalid option\n";
      }
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
