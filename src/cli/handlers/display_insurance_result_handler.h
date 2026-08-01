#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayInsuranceResultHandler : public MessageHandler {
public:
  DisplayInsuranceResultHandler() {}

  std::string getName() const override {
    return "DisplayHandResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Win") {
      std::cout << "Insurance Bet Wins!\n";
      return;
    }

    if (msg->getBody() == "Lose") {
      std::cout << "Insurance Bet Loses.\n";
      return;
    }

    logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
  }
};
