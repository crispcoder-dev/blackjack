#pragma once

#include "message.h"
#include <string>

class InsuranceMessage : public Message {
public:
  InsuranceMessage(std::string recipient, std::string body) {
    setName("InsuranceMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
