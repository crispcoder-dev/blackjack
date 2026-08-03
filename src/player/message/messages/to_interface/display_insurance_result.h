#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class DisplayInsuranceResultMessage : public Message {
public:
  DisplayInsuranceResultMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return pi_msg::DisplayInsuranceResult;
  }
};
