#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_kind.h"
#include <string>

class WagerMessage : public Message {
public:
  WagerMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::Wager;
  }
};
