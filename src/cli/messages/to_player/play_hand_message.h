#pragma once

#include "message.h"
#include <string>

class PlayHandMessage : public Message {
public:
  PlayHandMessage(std::string recipient, std::string body) {
    setName("PlayHandMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
