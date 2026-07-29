#pragma once

#include "bjlogger.h"
#include "ipc/connection.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_queue.h"
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class UNIXSocketClient {
public:
  UNIXSocketClient(const std::string &name, const std::shared_ptr<MessageFactory> &message_factory)
      : name_(name), message_factory_(message_factory), is_connected_(false) {

    queue_ = std::make_shared<MessageQueue>();
  }

  /**
   * Connects to unix socket at address.
   * Throws runtime exception if connection fails.
   */
  void connect(const std::string &address) {
    // Bind socket
    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient:: failed to create socket");
      throw std::runtime_error("UNIXSocketClient: failed to create socket");
    }

    // Construct sun family path
    struct sockaddr_un server_addr;
    memset(&server_addr.sun_path, 0, sizeof(server_addr.sun_path));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, address.c_str(), sizeof(server_addr.sun_path) - 1);

    // Attempt connection
    if (::connect(sockfd, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_un)) == -1) {
      close(sockfd);
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: failed to connect to " + address);
      throw std::runtime_error("UNIXSocketClient: failed to connect");
    }

    // Handshake: tell the server who we are.
    uint8_t name_len = (uint8_t)name_.size();
    if ((write(sockfd, &name_len, sizeof(name_len)) == -1) || (write(sockfd, name_.c_str(), name_.length()) == -1)) {
      close(sockfd);
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: failed to send identification");
      throw std::runtime_error("UNIXSocketClient: failed handshake");
    }

    // Save connection
    conn_ = std::make_shared<Connection>(name_, sockfd, queue_, message_factory_);
    conn_->setNonBlocking();

    is_connected_ = true;
  }

  bool isConnected() const {
    return is_connected_;
  }

  /**
   * Encodes and sends a message over the unix socket.
   */
  void sendMessage(const std::shared_ptr<Message> &msg) {
    logger.LOG(bjlogger::INFO, "UNIXSocketClient: sending " + msg->getName() + " to " + msg->getRecipient());
    conn_->sendMessage(msg);
  }

  /**
   * Utility function for receiving messages over the unix socket.
   */
  void pump() {
    conn_->pump();
  }

  /**
   * Stores a message in the message queue.
   * This method is exposed so a system can send itself a message without using the socket.
   */
  void receiveMessage(const std::shared_ptr<Message> &msg) {
    queue_->receiveMessage(msg);
  }

  /**
   * Returns true if the local message queue has messages available.
   */
  bool hasMessages() const {
    return queue_->hasMessages();
  }

  /**
   * Consumes a message from the message queue.
   */
  std::shared_ptr<Message> getMessage() {
    return queue_->getMessage();
  }

private:
  std::string name_;
  std::shared_ptr<Connection> conn_;
  std::shared_ptr<MessageQueue> queue_;
  std::shared_ptr<MessageFactory> message_factory_;
  bool is_connected_;
};
