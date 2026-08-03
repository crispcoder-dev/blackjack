#pragma once

#include "cli/message/kinds.h"
#include "engine/message/kind.h"
#include "engine/message/message.h"
#include <string>

class PlayMessage : public Message {
public:
  PlayMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return cli_msg::Play;
  }
};
