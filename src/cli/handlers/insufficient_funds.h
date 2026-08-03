#pragma once

#include "engine/message/message.h"
#include "engine/message/handler.h"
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
