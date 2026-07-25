#pragma once

#include "message.h"
#include "message_kind.h"
#include <memory>

class MessageFactory {
public:
  virtual ~MessageFactory() {}
  virtual std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) = 0;
};
