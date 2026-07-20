#pragma once

#include "message.h"
#include <string>

class PlayerBlackjackMessage : public Message {
public:
  PlayerBlackjackMessage(std::string recipient, std::string body) {
    setName("PlayerBlackjackMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
