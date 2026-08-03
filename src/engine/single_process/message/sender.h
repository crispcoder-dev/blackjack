#pragma once

#include "engine/message/message.h"
#include "engine/message/sender.h"
#include <map>
#include <memory>
#include <string>

class SingleProcessMessageSender : public MessageSender {
public:
  SingleProcessMessageSender() {}

  const std::string getName() const override {
    return "SingleProcessMessageSender";
  }

  void registerReceiver(const std::shared_ptr<MessageReceiver> &receiver) override {
    registry_[receiver->getName()] = receiver;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) override {
    auto it = registry_.find(msg->getRecipient());
    if (it == registry_.end()) {
      return;
    }
    it->second->receiveMessage(msg);
  }

  bool isConnected() override {
    return true;
  }

private:
  std::map<std::string, std::shared_ptr<MessageReceiver>> registry_;
};
