#pragma once

#include "engine/message/message.h"
#include "engine/message/handler.h"
#include <iostream>
#include <memory>
#include <string>

class CLIRoundCompletedHandler : public MessageHandler {
public:
  CLIRoundCompletedHandler() {}

  std::string getName() const override {
    return "CLIRoundCompletedHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << "Round Completed.\n";
  }
};
