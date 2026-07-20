#pragma once

#include "message.h"
#include <string>

class QuitMessage : public Message {
public:
  QuitMessage(std::string recipient, std::string body) {
    setName("QuitMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
