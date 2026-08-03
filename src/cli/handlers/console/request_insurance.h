#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "engine/console/input_handler.h"
#include "engine/console/input_router.h"
#include "engine/message/sender.h"
#include <iostream>
#include <memory>
#include <string>

class InsuranceConsoleHandler : public ConsoleInputHandler {
public:
  InsuranceConsoleHandler(const std::shared_ptr<MessageSender> &sender,
                          const std::shared_ptr<ConsoleInputRouter> &router)
      : sender_(sender), router_(router) {}

  void prompt() override {
    std::cout << "Insurance?: <Yes> <No>\n";
  }

  void handleLine(const std::string &input) override {
    if (input == "yes") {
      sender_->sendMessage(std::make_shared<InsuranceMessage>("Player", "Accepted"));
      router_->clearHandler();
    } else if (input == "no") {
      sender_->sendMessage(std::make_shared<InsuranceMessage>("Player", "Rejected"));
      router_->clearHandler();
    } else {
      std::cout << "Invalid option\n";
      prompt();
    }
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<ConsoleInputRouter> router_;
};
