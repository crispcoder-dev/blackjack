#pragma once

#include "message.h"
#include <string>

class RestartMessage : public Message {
public:
  RestartMessage(std::string recipient, std::string body) {
    setName("RestartMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
