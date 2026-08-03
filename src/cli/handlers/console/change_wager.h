#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "engine/console/input_handler.h"
#include "engine/console/input_router.h"
#include "engine/message/sender.h"
#include "utils.h"
#include <iostream>
#include <memory>

class ChangeWagerConsoleInputHandler : public ConsoleInputHandler {
public:
  ChangeWagerConsoleInputHandler(const std::shared_ptr<MessageSender> &message_sender,
                                 const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(message_sender), router_(router) {}

  void prompt() override {
    std::cout << "Enter an amount between 25 and 3000 to wager:\n";
  }

  void promptBadInteger() {
    std::cout << "Input must be a positive integer between 25 and 3000.\n";
  }

  void promptOutOfRange() {
    std::cout << "Invalid amount. Min is 25. Max is 3000.\n";
  }

  void handleLine(const std::string &input) override {
    if (!utils::is_integer(input)) {
      promptBadInteger();
      prompt();
      return;
    }

    int amount = std::stoi(input);
    if (!(amount >= 25 && amount <= 3000)) {
      promptOutOfRange();
    }

    sender_->sendMessage(std::make_shared<ChangeWagerMessage>("Player", std::to_string(amount)));
    router_->clearHandler();
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
