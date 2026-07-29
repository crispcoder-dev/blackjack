#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_kind.h"
#include <string>

class HandResultMessage : public Message {
public:
  HandResultMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::HandResult;
  }
};
