#pragma once

#include <memory>
#include "message.h"
#include "message_receiver.h"

class MessageSender{
  public:
    virtual void registerReceiver(std::shared_ptr<MessageReceiver> m) = 0;
    virtual void sendMessage(Message msg) = 0;
};
