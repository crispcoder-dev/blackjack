#pragma once

#include "message.h"
#include "message_receiver.h"
#include <queue>
#include <string>

class MessageQueue : public MessageReceiver {
public:
  MessageQueue() {}
  MessageQueue(std::string name) { name_ = name; }

  Message getMessage() {
    Message msg = queue_.front();
    queue_.pop();
    return msg;
  }

  void receiveMessage(Message message) { queue_.push(message); }

  bool hasMessages() { return !queue_.empty(); }

  std::string getName() { return name_; }

private:
  std::queue<Message> queue_;
  std::string name_;
};
