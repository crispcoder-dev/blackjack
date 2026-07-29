#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_receiver.h"
#include <memory>
#include <queue>
#include <string>

class MessageQueue : public MessageReceiver {
public:
  MessageQueue() {
    max_size_ = 1000;
  }
  MessageQueue(const std::string &name) {
    max_size_ = 1000;
    name_ = name;
  }

  std::shared_ptr<Message> getMessage() override {
    std::shared_ptr<Message> msg = queue_.front();
    queue_.pop();
    return msg;
  }

  void receiveMessage(const std::shared_ptr<Message> &message) override {
    if (queue_.size() >= max_size_) {
      logger.LOG(bjlogger::ERROR, "MessageQueue: queue is full!");
      return;
    }
    queue_.push(message);
  }

  bool hasMessages() const override {
    return !queue_.empty();
  }

  std::string getName() const override {
    return name_;
  }

private:
  std::queue<std::shared_ptr<Message>> queue_;
  std::string name_;
  uint32_t max_size_;
};
