#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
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
    logger.LOG(bjlogger::INFO, "MessageSender::Routing message " + msg->getName() + " to " + msg->getRecipient());
    logger.LOG(bjlogger::DEBUG, "Body: \n" + msg->getBody());

    auto it = registry_.find(msg->getRecipient());
    if (it == registry_.end()) {
      logger.LOG(bjlogger::LL::ERROR, "MessageSender:: No receiver for " + msg->getName() + " to " + msg->getRecipient());
      logger.LOG(bjlogger::LL::ERROR, "Body: \n" + msg->getBody());
    }
    it->second->receiveMessage(msg);
  }

  bool isConnected() override {
    return true;
  }

private:
  std::map<std::string, std::shared_ptr<MessageReceiver>> registry_;
};
