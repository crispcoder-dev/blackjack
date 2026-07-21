#pragma once

#include "message.h"
#include "message_kind.h"
#include <string>

class RequestInputMessage : public Message {
public:
  RequestInputMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::RequestInput;
  }
};
