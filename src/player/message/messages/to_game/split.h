#pragma once

#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class SplitMessage : public Message {
public:
  SplitMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return gp_msg::Split;
  }
};
