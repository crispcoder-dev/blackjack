#pragma once

#include "message.h"
#include <string>

class PlayerSurrenderedMessage : public Message {
public:
  PlayerSurrenderedMessage(std::string recipient, std::string body) {
    setName("PlayerSurrenderedMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
