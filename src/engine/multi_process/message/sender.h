#pragma once

#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "ipc/unix_socket/client.h"
#include "ipc/unix_socket/server.h"
#include <memory>
#include <string>

class MultiProcessMessageSender : public MessageSender {
public:
  MultiProcessMessageSender(const std::shared_ptr<UNIXSocketClient> &client,
                            const std::shared_ptr<UNIXSocketServer> &server)
      : client_(client), server_(server) {}

  /**
   * Returns the name of the sender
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
      // TODO: LOG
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
   * Returns true if no receiver, or the receiver is connected
   */
  bool isConnected() override {
    return !client_ || client_->isConnected();
  }

  /**
   * Set the peer connection path and name for reconnect.
   */
  void setReconnectTarget(const std::string &peer_path, const std::string &peer_name) {
    reconnect_path_ = peer_path;
    reconnect_name_ = peer_name;
  }

  /**
   * Reconnects on an interval if disconnected.
   */
  bool reconnect() override {
    if (!client_ || client_->isConnected() || reconnect_path_.empty()) {
      return false;
    }

    auto now = std::chrono::steady_clock::now();
    if (now - last_attempt_ < std::chrono::milliseconds(200)) {
      return false;
    }
    last_attempt_ = now;

    return client_->connect(reconnect_path_, reconnect_name_);
  }

private:
  std::vector<std::pair<std::string, bool>> receiver_registry_;
  std::shared_ptr<UNIXSocketClient> client_;
  std::shared_ptr<UNIXSocketServer> server_;
  std::string reconnect_path_;
  std::string reconnect_name_;
  std::chrono::steady_clock::time_point last_attempt_;
};
