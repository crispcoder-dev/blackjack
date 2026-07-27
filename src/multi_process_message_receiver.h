#pragma once

#include "message.h"
#include "message_receiver.h"
#include "unix_socket_client.h"
#include "unix_socket_server.h"
#include <memory>
#include <string>

class MultiProcessMessageReceiver : public MessageReceiver {
public:
  MultiProcessMessageReceiver(const std::string &name,
                              const std::shared_ptr<UNIXSocketClient> &client,
                              const std::shared_ptr<UNIXSocketServer> &server)
      : name_(name), client_(client), server_(server) {}

  std::shared_ptr<Message> getMessage() override {
    if (client_ && client_->hasMessages()) {
      return client_->getMessage();
    }

    if (server_ && server_->hasMessages()) {
      return server_->getMessage();
    }

    logger.LOG(bjlogger::ERROR, "FATAL: returning null pointer for getMessage()");
    return nullptr;
  }

  void receiveMessage(const std::shared_ptr<Message> &msg) override {
    if (client_) {
      client_->receiveMessage(msg);
    }
    if (server_) {
      server_->receiveMessage(msg);
    }
  }

  bool hasMessages() override {
    return (client_ && client_->hasMessages()) || (server_ && server_->hasMessages());
  }

  std::string getName() const override {
    return name_;
  }

private:
  std::shared_ptr<UNIXSocketServer> server_;
  std::shared_ptr<UNIXSocketClient> client_;
  std::string name_;
};
