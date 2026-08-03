#pragma once

#include "engine/message/message.h"
#include "engine/message/message_kind.h"
#include <string>

class CheckBalanceMessage : public Message {
public:
  CheckBalanceMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::CheckBalance;
  }
};
