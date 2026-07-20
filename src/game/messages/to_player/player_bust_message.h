#pragma once

#include "message.h"
#include <string>

class PlayerBustMessage : public Message {
public:
  PlayerBustMessage(std::string recipient, std::string body) {
    setName("PlayerBustMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
