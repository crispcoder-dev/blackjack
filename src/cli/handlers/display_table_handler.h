#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayTableHandler : public MessageHandler {
public:
  DisplayTableHandler() {}

  std::string getName() const override {
    return "DisplayTableHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::cout << msg->getBody() << "\n";
  }
};
