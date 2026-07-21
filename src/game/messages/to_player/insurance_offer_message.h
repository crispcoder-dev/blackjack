#pragma once

#include "message.h"
#include "message_kind.h"
#include <string>

class InsuranceOfferMessage : public Message {
public:
  InsuranceOfferMessage(const std::string &recipient, const std::string &body) {
    setRecipient(recipient);
    setBody(body);
  }

  MessageKind kind() const override {
    return MessageKind::InsuranceOffer;
  }
};
