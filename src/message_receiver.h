#pragma once

#include "message.h"

class MessageReceiver {
public:
  virtual void receiveMessage(Message msg) = 0;
  virtual Message getMessage() = 0;
  virtual bool hasMessages() = 0;
  virtual std::string getName() = 0;
};
