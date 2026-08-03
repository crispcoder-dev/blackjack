#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class ChangeWagerResponseMessage : public Message {
public:
  ChangeWagerResponseMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return pi_msg::ChangeWagerResponse;
  }
};
