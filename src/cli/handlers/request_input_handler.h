#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

#include "cli/messages/to_player/input_message.h"
#include "utils.h"
#include <iostream>
#include <sstream>
#include <vector>

class RequestInputHandler : public MessageHandler {
public:
  RequestInputHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "RequestInputHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::vector<std::string> options;
    std::stringstream ss;
    ss << msg->getBody();
    std::string opt = "";
    while (std::getline(ss, opt)) {
      opt.erase(std::remove(opt.begin(), opt.end(), '\n'), opt.cend());
      options.push_back(opt);
    }

    while (true) {
      std::cout << "Select: ";
      for (auto const &option : options) {
        std::cout << "<" << option << "> ";
      }
      std::cout << "\n";
      std::string input = "";
      Utils::receiveInput(std::cin, input);
      if (input == "hit") {
        message_sender_->sendMessage(std::make_shared<InputMessage>("Player", "Hit"));
        break;
      }

      if (input == "stand") {
        message_sender_->sendMessage(std::make_shared<InputMessage>("Player", "Stand"));
        break;
      }

      if (input == "double down") {
        message_sender_->sendMessage(std::make_shared<InputMessage>("Player", "DoubleDown"));
        break;
      }

      if (input == "split") {
        message_sender_->sendMessage(std::make_shared<InputMessage>("Player", "Split"));
        break;
      }

      if (input == "surrender") {
        message_sender_->sendMessage(std::make_shared<InputMessage>("Player", "Surrender"));
        break;
      }

      std::cout << "Invalid option\n";
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
