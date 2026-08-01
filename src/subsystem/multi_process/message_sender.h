#pragma once

#include "bjlogger.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_sender.h"
#include <memory>
#include <string>

class MultiProcessMessageSender : public MessageSender {
public:
  MultiProcessMessageSender(const std::shared_ptr<UNIXSocketClient> &client,
                            const std::shared_ptr<UNIXSocketServer> &server)
      : client_(client), server_(server) {}

  /**
   * Returns the name of the class
   */
  const std::string getName() const override {
    return "MultiProcessMessageSender";
  }

  /**
   * Sends a message if a receiver is registered for it.
   * Registered receivers are either a client or server connection,
   * and this method sends through the appropriate channel.
   */
  void sendMessage(const std::shared_ptr<Message> &msg) override {
    logger.LOG(bjlogger::INFO, getName() + ":Routing message " + msg->getName() + " to " + msg->getRecipient());
    logger.LOG(bjlogger::DEBUG, "Body: \n" + msg->getBody());

    // Send the message to every receiver registered under the recipient's name
    bool found = false;
    for (const auto &r : receiver_registry_) {
      if (r.first == msg->getRecipient()) {
        found = true;
        if (r.second && client_) {
          client_->sendMessage(msg);
        } else if (server_) {
          server_->sendMessage(msg);
        }
      }
    }

    if (!found) {
      logger.LOG(bjlogger::LL::ERROR, getName() + ": No receiver for " + msg->getName() + " to " + msg->getRecipient());
    }
  }

  /**
   * Adds a receiver to the registry and marks if the sender should use the client or server.
   */
  void
  registerReceiver(const std::string &name, bool is_client = true) {
    receiver_registry_.push_back({ name, is_client });
  }

  /**
   * Registers a message receiver as a client receiver.
   */
  void registerReceiver(const std::shared_ptr<MessageReceiver> &msg_receiver) override {
    registerReceiver(msg_receiver->getName(), true);
  }

  /**
   * Returns true if the receiver is connected
   */
  bool isConnected() override {
    return client_ && client_->isConnected();
  }

private:
  std::vector<std::pair<std::string, bool>> receiver_registry_;
  std::shared_ptr<UNIXSocketClient> client_;
  std::shared_ptr<UNIXSocketServer> server_;
};
