#pragma once

#include "engine/message/message.h"
#include "engine/message/message_kind.h"
#include <string>

class NullMessage : public Message {
public:
  NullMessage() {}
  NullMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::Null;
  }
};
