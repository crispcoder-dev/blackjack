#pragma once

#include "message.h"
#include "message_receiver.h"
#include <memory>
#include <queue>
#include <string>

class MessageQueue : public MessageReceiver {
public:
  MessageQueue() {}
  MessageQueue(const std::string &name) {
    name_ = name;
  }

  std::shared_ptr<Message> getMessage() override {
    std::shared_ptr<Message> msg = queue_.front();
    queue_.pop();
    return msg;
  }

  void receiveMessage(const std::shared_ptr<Message> &message) override {
    queue_.push(message);
  }

  bool hasMessages() override {
    return !queue_.empty();
  }

  std::string getName() const override {
    return name_;
  }

private:
  std::queue<std::shared_ptr<Message>> queue_;
  std::string name_;
};
