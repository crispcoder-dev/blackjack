#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "player/message/messages/to_interface/display_balance.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayBalanceHandler : public MessageHandler {
public:
  DisplayBalanceHandler() {}

  std::string getName() const override {
    return "DisplayBalanceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    DisplayBalanceMessage balance_msg(msg->getRecipient(), msg->getBody());
    std::cout << "Balance is " << balance_msg.balance() << "\n";
  }
};
