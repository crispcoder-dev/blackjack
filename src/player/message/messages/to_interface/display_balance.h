#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "player/message/kinds.h"
#include <string>

class DisplayBalanceMessage : public Message {
public:
  DisplayBalanceMessage(const std::string &recipient, size_t balance)
      : balance_(balance) {
    setRecipient(recipient);
    setBody(std::to_string(balance));
  }

  DisplayBalanceMessage(const std::string &recipient, const std::string &body)
      : balance_(std::stoi(body)) {
    setRecipient(recipient);
    setBody(body);
  }

  size_t balance() const {
    return balance_;
  }

  MessageKind kind() const override {
    return pi_msg::DisplayBalance;
  }

private:
  size_t balance_;
};
