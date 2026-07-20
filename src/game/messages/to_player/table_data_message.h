#pragma once

#include "message.h"
#include <string>

class TableDataMessage : public Message {
public:
  TableDataMessage(std::string recipient, std::string body) {
    setName("TableDataMessage");
    setRecipient(recipient);
    setBody(body);
  }
};
