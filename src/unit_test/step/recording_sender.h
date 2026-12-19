#pragma once

#include "engine/message/message.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

/**
 * Message sender for tests. A message addressed to a registered receiver is
 * delivered to it. Every other message is kept, in the order it was sent, so
 * a test can check exactly what the subsystem under test sent and to whom.
 */
class RecordingMessageSender : public MessageSender {
public:
  const std::string getName() const override {
    return "RecordingMessageSender";
  }

  void registerReceiver(const std::shared_ptr<MessageReceiver> &receiver) override {
    receivers_[receiver->getName()] = receiver;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) override {
    auto it = receivers_.find(msg->getRecipient());
    if (it != receivers_.end()) {
      it->second->receiveMessage(msg);
      return;
    }
    sent_.push_back(msg);
  }

  bool isConnected() override {
    return true;
  }

  /**
   * Returns the recorded messages in send order and clears the record.
   */
  std::vector<std::shared_ptr<Message>> takeSent() {
    std::vector<std::shared_ptr<Message>> taken;
    taken.swap(sent_);
    return taken;
  }

private:
  std::map<std::string, std::shared_ptr<MessageReceiver>> receivers_;
  std::vector<std::shared_ptr<Message>> sent_;
};
