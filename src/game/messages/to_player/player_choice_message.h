#pragma once

#include "message.h"
#include <string>

class PlayerChoiceMessage : public Message {
public:
  PlayerChoiceMessage(std::string recipient, std::string body) {
    setName("PlayerChoiceMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
