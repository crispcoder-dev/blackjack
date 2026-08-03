#pragma once

#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class HitMessage : public Message {
public:
  HitMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return gp_msg::Hit;
  }
};
