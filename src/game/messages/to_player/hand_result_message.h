#pragma once

#include "message.h"
#include <string>

class HandResultMessage : public Message {
public:
  HandResultMessage(std::string recipient, std::string body) {
    setName("HandResultMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
