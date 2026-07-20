#pragma once

#include "message.h"
#include <string>

class CheckBalanceMessage : public Message {
public:
  CheckBalanceMessage(std::string recipient, std::string body) {
    setName("CheckBalanceMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
