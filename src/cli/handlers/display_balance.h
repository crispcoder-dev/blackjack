#pragma once

#include "engine/message/message.h"
#include "engine/message/handler.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayBalanceHandler : public MessageHandler {
public:
  DisplayBalanceHandler() {}

  std::string getName() const override {
    return "DisplayBalanceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << "Balance is " << msg->getBody() << "\n";
  }
};
