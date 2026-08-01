#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include <iostream>
#include <memory>
#include <string>

class CashInResponseHandler : public MessageHandler {
public:
  CashInResponseHandler() {}

  std::string getName() const override {
    return "CashInReponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      std::cout << "Cash in successful.\n";
      return;
    }

    if (msg->getBody() == "Rejected") {
      std::cout << "Cash in failed.\n";
      logger.LOG(bjlogger::ERROR, getName() + ": cash in failed.");
      return;
    }

    logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
  }
};
