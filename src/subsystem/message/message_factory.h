#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_kind.h"
#include <memory>

class MessageFactory {
public:
  virtual ~MessageFactory() {}
  virtual std::shared_ptr<Message> create(
      MessageKind kind,
      const std::string &recipient,
      const std::string &body) = 0;
};
