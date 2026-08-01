#pragma once

#include "cli/messages/to_player/cash_in_message.h"
#include "subsystem/console_input_handler.h"
#include "subsystem/console_input_router.h"
#include "subsystem/message/message_sender.h"
#include "utils/utils.h"
#include <iostream>
#include <memory>

class CashInConsoleInputHandler : public ConsoleInputHandler {
public:
  CashInConsoleInputHandler(const std::shared_ptr<MessageSender> &message_sender,
                            const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(message_sender), router_(router) {}

  void prompt() override {
    std::cout << "Enter an amount between 25 and 10000 to cash in:\n";
  }

  void promptBadInteger() {
    std::cout << "Input must be a positive integer greater than 25 and less than 10000.\n";
  }

  void promptOutOfRange() {
    std::cout << "Invalid amount. Min is 25. Max is 10000.\n";
  }

  void handleLine(const std::string &input) override {
    if (!Utils::isInteger(input)) {
      promptBadInteger();
      prompt();
      return;
    }

    int amount = std::stoi(input);
    if (!(amount >= 25 && amount <= 10000)) {
      promptOutOfRange();
      prompt();
      return;
    }

    sender_->sendMessage(std::make_shared<CashInMessage>("Player", std::to_string(amount)));
    router_->clearHandler();
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
