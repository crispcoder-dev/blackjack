#pragma once

#include "engine/message/message.h"
#include "engine/message/receiver.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include <cassert>
#include <cstdlib>
#include <memory>
#include <string>

class MultiProcessMessageReceiver : public MessageReceiver {
public:
  MultiProcessMessageReceiver(const std::string &name,
                              const std::shared_ptr<UNIXSocketClient> &client,
                              const std::shared_ptr<UNIXSocketServer> &server)
      : name_(name), client_(client), server_(server) {}

  /**
   * Pulls bytes from client and server and stores in queue.
   */
  void pump() override {
    if (client_) {
      client_->pump();
    }
    if (server_) {
      server_->pump();
    }
  }

  /**
   * Pulls a message from the message queue.
   * Message will be pulled from client queue first, and if empty, pulled from server queue.
   */
  std::shared_ptr<Message> getMessage() override {
    if (client_ && client_->hasMessages()) {
      return client_->getMessage();
    }

    if (server_ && server_->hasMessages()) {
      return server_->getMessage();
    }

    assert(false && "Must not pull messages from empty message receiver!");
    std::abort(); // assert is compiled out under NDEBUG
  }

  /**
   * Stores a message in the underlying message queue.
   * Since we could have a client and/or a server, we only store in one.
   */
  void receiveMessage(const std::shared_ptr<Message> &msg) override {
    if (client_) {
      client_->receiveMessage(msg);
    } else if (server_) {
      server_->receiveMessage(msg);
    }
  }

  /**
   * Returns true if any messages are present in either client or server.
   */
  bool hasMessages() const override {
    return (client_ && client_->hasMessages()) || (server_ && server_->hasMessages());
  }

  /**
   * Gets the receiver name.
   */
  std::string getName() const override {
    return name_;
  }

private:
  std::shared_ptr<UNIXSocketServer> server_;
  std::shared_ptr<UNIXSocketClient> client_;
  std::string name_;
};
