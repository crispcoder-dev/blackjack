#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_receiver.h"
#include <memory>

class MessageSender {
public:
  virtual ~MessageSender() {}
  virtual void registerReceiver(const std::shared_ptr<MessageReceiver> &msg_receiver) = 0;
  virtual void sendMessage(const std::shared_ptr<Message> &msg) = 0;
  virtual bool isConnected() = 0;
};
