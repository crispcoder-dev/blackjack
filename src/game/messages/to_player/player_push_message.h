#pragma once

#include "message.h"
#include <string>

class PlayerPushMessage : public Message {
public:
  PlayerPushMessage(std::string recipient, std::string body) {
    setName("PlayerPushMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
