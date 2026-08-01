#pragma once

#include "cli/messages/to_player/choice_message.h"
#include "subsystem/console_input_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message_sender.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class RequestChoiceConsoleHandler : public ConsoleInputHandler {
public:
  RequestChoiceConsoleHandler(
      const std::shared_ptr<MessageSender> &sender,
      const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(sender), router_(router) {}

  void prompt() override {
    std::cout << "Select: ";
    for (auto const &option : options_) {
      std::cout << "<" << option << "> ";
    }
    std::cout << "\n";
  }

  void handleLine(const std::string &input) override {
    if (input == "hit") {
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", "Hit"));
      router_->clearHandler();
    } else if (input == "stand") {
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", "Stand"));
      router_->clearHandler();
    } else if (input == "double down") {
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", "DoubleDown"));
      router_->clearHandler();
    } else if (input == "split") {
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", "Split"));
      router_->clearHandler();
    } else if (input == "surrender") {
      sender_->sendMessage(std::make_shared<ChoiceMessage>("Player", "Surrender"));
      router_->clearHandler();
    } else {
      std::cout << "Invalid option\n";
      prompt();
    }
  }

  void setPlayerOptions(std::vector<std::string> &options) {
    options_ = options;
  }

private:
  std::vector<std::string> options_;
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
