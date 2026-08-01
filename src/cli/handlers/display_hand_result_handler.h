#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayHandResultHandler : public MessageHandler {
public:
  DisplayHandResultHandler() {}

  std::string getName() const override {
    return "DisplayHandResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << msg->getBody() << "\n";
  }
};
