#pragma once

#include "message.h"
#include "message_receiver.h"
#include <memory>

class MessageSender {
public:
  virtual ~MessageSender() {}
  virtual void registerReceiver(std::shared_ptr<MessageReceiver> m) = 0;
  virtual void sendMessage(const std::shared_ptr<Message> &msg) = 0;
};
