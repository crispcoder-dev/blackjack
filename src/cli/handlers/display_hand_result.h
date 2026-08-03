#pragma once

#include "engine/message/message.h"
#include "engine/message/handler.h"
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
