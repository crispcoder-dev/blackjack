#pragma once

#include "subsystem/message/message.h"
#include <memory>
#include <string>

class MessageReceiver {
public:
  virtual ~MessageReceiver() {}
  virtual void receiveMessage(const std::shared_ptr<Message> &msg) = 0;
  virtual std::shared_ptr<Message> getMessage() = 0;
  virtual bool hasMessages() const = 0;
  virtual std::string getName() const = 0;
};
