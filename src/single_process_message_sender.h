#pragma once

#include "bjlogger.h"
#include "message.h"
#include "message_sender.h"
#include <map>
#include <memory>
#include <string>

class SingleProcessMessageSender : public MessageSender {
public:
  SingleProcessMessageSender() {}

  void registerReceiver(std::shared_ptr<MessageReceiver> receiver) override {
    registry_[receiver->getName()] = receiver;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) override {
    logger.LOG(bjlogger::INFO, "MessageSender::Routing message " + msg->getName() + " to " + msg->getRecipient());
    logger.LOG(bjlogger::INFO, msg->getBody());

    auto it = registry_.find(msg->getRecipient());
    if (it == registry_.end()) {
      logger.LOG(bjlogger::LOG_LEVEL::ERROR, "MessageSender:: No receiver for " + msg->getName() + " to " + msg->getRecipient());
      logger.LOG(bjlogger::ERROR, msg->getBody());
    }
    it->second->receiveMessage(msg);
  }

private:
  std::map<std::string, std::shared_ptr<MessageReceiver>> registry_;
};
