#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class PlayResponseHandler : public MessageHandler {
public:
  PlayResponseHandler() {}

  std::string getName() const override {
    return "PlayResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      return;
    }

    if (msg->getBody() == "Rejected") {
      std::cout << "Play hand rejected.\n";
      return;
    }

    logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
  }
};
