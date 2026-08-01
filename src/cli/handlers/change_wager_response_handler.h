#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class ChangeWagerResponseHandler : public MessageHandler {
public:
  ChangeWagerResponseHandler() {}

  std::string getName() const override {
    return "ChangeWagerResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      std::cout << "Changed wager sucessfully\n";
      return;
    }

    if (msg->getBody() == "Rejected") {
      std::cout << "Change wager rejected\n";
      return;
    }

    logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
  }

private:
};
