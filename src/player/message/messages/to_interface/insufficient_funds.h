#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class InsufficientFundsMessage : public Message {
public:
  InsufficientFundsMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return pi_msg::InsufficientFunds;
  }
};
