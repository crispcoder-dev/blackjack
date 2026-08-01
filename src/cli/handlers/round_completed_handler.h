#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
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
