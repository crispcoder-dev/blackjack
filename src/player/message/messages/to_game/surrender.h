#pragma once

#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class PlayerSurrenderMessage : public Message {
public:
  PlayerSurrenderMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return gp_msg::PlayerSurrender;
  }
};
