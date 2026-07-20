#pragma once

#include "message.h"
#include <string>

class CashInMessage : public Message {
public:
  CashInMessage(std::string recipient, std::string body) {
    setName("CashInMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
