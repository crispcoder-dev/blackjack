#pragma once

#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class WagerMessage : public Message {
public:
  WagerMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return gp_msg::Wager;
  }
};
