#pragma once

#include "message.h"
#include <string>

class InputMessage : public Message {
public:
  InputMessage(std::string recipient, std::string body) {
    setName("InputMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
