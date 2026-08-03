#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "game/message/kinds.h"
#include <string>

class WinMessage : public Message {
public:
  WinMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return gp_msg::Win;
  }
};
