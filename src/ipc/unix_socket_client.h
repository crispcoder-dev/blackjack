#pragma once

#include "message_sender.h"

class UNIXSocketClient : MessageSender {
public:
  UNIXSocketClient(const std::string &address) {
  }

  void registerReceiver(std::shared_ptr<MessageReceiver> m) override {
  }

  void sendMessage(std::shared_ptr<Message> msg) {
  }

private:
  int sockfd_;
};
