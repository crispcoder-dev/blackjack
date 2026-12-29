#pragma once

#include "bjlogger.h"
#include "engine/message/factory.h"
#include "engine/message/queue.h"
#include "ipc/connection.h"
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class UNIXSocketClient {
public:
  UNIXSocketClient(const std::string &local_name, const std::shared_ptr<MessageFactory> &message_factory)
      : local_name_(local_name), message_factory_(message_factory) {

    queue_ = std::make_shared<MessageQueue>();
  }

  /**
   * Connects to unix socket at address.
   * Returns false if the connection could not be made, so the caller can retry.
   */
  bool connect(const std::string &address, const std::string &peer_name) {
    // Bind socket
    int sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd == -1) {
      logger.LOG(bjlogger::ERROR, local_name_ + ": failed to create socket");
      return false;
    }

    // Construct sun family path
    struct sockaddr_un server_addr;
    memset(&server_addr.sun_path, 0, sizeof(server_addr.sun_path));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, address.c_str(), sizeof(server_addr.sun_path) - 1);

    // Attempt connection
    if (::connect(sockfd, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_un)) == -1) {
      close(sockfd);
      // The peer may not be listening yet and the caller retries, so log only
      // the first failure in a row.
      if (!connect_failure_logged_) {
        logger.LOG(bjlogger::INFO, local_name_ + ": failed to connect to " + address + ", will keep retrying");
        connect_failure_logged_ = true;
      }
      return false;
    }

    // Handshake: tell the server who we are.
    uint8_t name_len = (uint8_t)local_name_.size();
    if ((write(sockfd, &name_len, sizeof(name_len)) == -1) || (write(sockfd, local_name_.c_str(), local_name_.length()) == -1)) {
      close(sockfd);
      if (!handshake_failure_logged_) {
        logger.LOG(bjlogger::ERROR, local_name_ + ": failed to send identification, will keep retrying");
        handshake_failure_logged_ = true;
      }
      return false;
    }

    // Save connection
    conn_ = std::make_shared<Connection>(peer_name, sockfd, queue_, message_factory_);
    conn_->setNonBlocking();
    connect_failure_logged_ = false;
    handshake_failure_logged_ = false;

    return true;
  }

  bool isConnected() const {
    return conn_ != nullptr;
  }

  /**
   * Encodes and sends a message over the unix socket.
   */
  void sendMessage(const std::shared_ptr<Message> &msg) {
    if (!conn_) {
      logger.LOG(bjlogger::ERROR, local_name_ + ": not connected, dropping " + msg->getName());
      return;
    }
    logger.LOG(bjlogger::INFO, local_name_ + ": sending " + msg->getName() + " to " + msg->getRecipient());
    conn_->sendMessage(msg);
  }

  /**
   * Called every tick. Writes any bytes still waiting to be sent, then
   * receives messages over the unix socket.
   */
  void pump() {
    if (conn_) {
      conn_->flushSendBuffer();
      conn_->pump();
    }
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
  std::string local_name_;
  std::shared_ptr<Connection> conn_;
  std::shared_ptr<MessageQueue> queue_;
  std::shared_ptr<MessageFactory> message_factory_;
  bool connect_failure_logged_ = false;
  bool handshake_failure_logged_ = false;
};
