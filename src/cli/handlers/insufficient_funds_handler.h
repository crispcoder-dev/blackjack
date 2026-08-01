#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class InsufficientFundsHandler : public MessageHandler {
public:
  InsufficientFundsHandler() {}

  std::string getName() const override {
    return "InsufficientFundsHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << msg->getBody() << "\n";
  }
};
