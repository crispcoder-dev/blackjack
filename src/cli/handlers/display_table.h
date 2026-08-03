#pragma once

#include "engine/message/message.h"
#include "engine/message/handler.h"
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
