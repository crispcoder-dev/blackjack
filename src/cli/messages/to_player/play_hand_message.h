#pragma once

#include "message.h"
#include "message_kind.h"
#include <string>

class PlayHandMessage : public Message {
public:
  PlayHandMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::PlayHand;
  }
};
