#pragma once
#include "message_kind.h"
#include <string>

class Message {
public:
  Message() {}
  virtual ~Message() {}

  virtual void setBody(const std::string &body) {
    body_ = body;
  }

  virtual std::string getBody() const {
    return body_;
  }

  virtual void setRecipient(const std::string &recipient) {
    recipient_ = recipient;
  }
  virtual std::string getRecipient() const {
    return recipient_;
  }

  virtual MessageKind kind() const = 0;

  std::string getName() const {
    return messageKindToString(kind());
  }

private:
  std::string body_;
  std::string recipient_;
};
