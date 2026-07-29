#pragma once

#include "subsystem/message/message.h"
#include <memory>
#include <string>

class MessageHandler {
public:
  virtual ~MessageHandler() {}
  virtual void handle(const std::shared_ptr<Message> &msg) = 0;
  virtual std::string getName() const = 0;

private:
  std::string name_;
};
