#pragma once

#include "cli/message/kinds.h"
#include "engine/message/message.h"
#include <string>

class ChangeWagerMessage : public Message {
public:
  ChangeWagerMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return cli_msg::ChangeWager;
  }
};
