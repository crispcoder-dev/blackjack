#pragma once

#include "message.h"
#include <string>

class PlayerLoseMessage : public Message {
public:
  PlayerLoseMessage(std::string recipient, std::string body) {
    setName("PlayerLoseMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
