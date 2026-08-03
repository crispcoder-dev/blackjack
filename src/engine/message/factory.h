#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include <memory>

class MessageFactory {
public:
  virtual ~MessageFactory() {}
  virtual std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) = 0;
};
