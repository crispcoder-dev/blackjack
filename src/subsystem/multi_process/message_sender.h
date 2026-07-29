#pragma once

#include "bjlogger.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
#include <map>
#include <memory>
#include <string>

class MultiProcessMessageSender : public MessageSender {
public:
  MultiProcessMessageSender(const std::shared_ptr<UNIXSocketClient> &client,
                            const std::shared_ptr<UNIXSocketServer> &server)
      : client_(client), server_(server) {}

  /**
   * Sends a message if a receiver is registered for it.
   * Registered receivers are either a client or server connection,
   * and this method sends through the appropriate channel.
   */
  void sendMessage(const std::shared_ptr<Message> &msg) override {
    logger.LOG(bjlogger::INFO, "MultiProcessMessageSender::Routing message " + msg->getName() + " to " + msg->getRecipient());
    logger.LOG(bjlogger::DEBUG, "Body: \n" + msg->getBody());

    // Find message receiver before sending
    auto it = registry_.find(msg->getRecipient());
    if (it == registry_.end()) {
      logger.LOG(bjlogger::LL::ERROR, "MessageSender:: No receiver for " + msg->getName() + " to " + msg->getRecipient());
      return;
    }

    // Send message through appropriate channel
    if (it->second && client_) {
      client_->sendMessage(msg);
    } else if (server_) {
      server_->sendMessage(msg);
    }
  }

  /**
   * Adds a receiver to the registry and marks if the sender should use the client or server.
   */
  void registerReceiver(const std::string &name, bool is_client) {
    registry_[name] = is_client;
  }

  void registerReceiver(const std::shared_ptr<MessageReceiver> &msg_receiver) override {
    // do nothing
  }

  /**
   * Returns true if the receiver is connected
   */
  bool isConnected() override {
    return client_ && client_->isConnected();
  }

private:
  std::map<std::string, bool> registry_;
  std::shared_ptr<UNIXSocketClient> client_;
  std::shared_ptr<UNIXSocketServer> server_;
};
