#pragma once

#include "message.h"
#include <string>

class PlayerWinMessage : public Message {
public:
  PlayerWinMessage(std::string recipient, std::string body) {
    setName("PlayerWinMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
