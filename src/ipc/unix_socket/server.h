#pragma once

#include "bjlogger.h"
#include "ipc/blackjack_handshake.h"
#include "ipc/connection_registry.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_factory.h"
#include "subsystem/message/message_queue.h"
#include <arpa/inet.h>
#include <cstring>
#include <fcntl.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class UNIXSocketServer {
public:
  UNIXSocketServer(const std::string &local_name,
                   const std::string &address,
                   const std::shared_ptr<MessageFactory> &message_factory)
      : local_name_(local_name), address_(address), message_factory_(message_factory) {

    // Unlink address if it is in use from a previous run.
    unlink(address_.c_str());
    listen_sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_sockfd_ == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to create socket");
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }

    // Construct sun_path for use with unix socket
    struct sockaddr_un server_sockaddr;
    memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
    server_sockaddr.sun_family = AF_UNIX;
    strncpy(server_sockaddr.sun_path, address.c_str(), sizeof(server_sockaddr.sun_path) - 1);

    // Bind socket to address
    if (bind(listen_sockfd_, (struct sockaddr *)&server_sockaddr, sizeof(struct sockaddr_un)) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to bind socket");
    }

    // Listen for socket connections
    if (listen(listen_sockfd_, 5) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to listen on socket");
    }

    // Set listen socket file descriptor to non blocking mode
    int flags = fcntl(listen_sockfd_, F_GETFL, 0);
    fcntl(listen_sockfd_, F_SETFL, flags | O_NONBLOCK);

    // Setup connection registry and handshake acceptor.
    queue_ = std::make_shared<MessageQueue>();
    connection_registry_ = std::make_shared<ConnectionRegistry>(queue_, message_factory_);
    handshake_ = std::make_shared<BlackjackHandshake>(listen_sockfd_, connection_registry_);
  }

  /**
   * Destructor clears connections and closes socket and unlinks address.
   */
  ~UNIXSocketServer() {
    if (listen_sockfd_ != -1) {
      close(listen_sockfd_);
      unlink(address_.c_str());
    }
  }

  const std::string getName() const {
    return "UNIXSocketServer";
  }

  /**
   * Get unix socket address
   */
  std::string getAddress() const {
    return address_;
  }

  /**
   * Sends a message this process constructed locally.
   * Routes to remote receiver only
   */
  void sendMessage(const std::shared_ptr<Message> &msg) {
    const std::string &recipient = msg->getRecipient();
    logger.LOG(bjlogger::INFO, getName() + ": sending " + msg->getName() + " to " + recipient);

    if (!connection_registry_->findConnection(recipient)) {
      logger.LOG(bjlogger::ERROR, getName() + ": no receiver registered for recipient '" + recipient + "'");
      return;
    }

    // Send message to all connections for the given recipient
    auto connections = connection_registry_->getConnections(recipient);
    for (const auto &c : connections) {
      c->sendMessage(msg);
    }
  }

  /**
   * Called every tick to read from connections
   */
  void pump() {
    handshake_->pump();
    connection_registry_->pump();
  }

  /**
   * Gets a message from the message queue.
   * This method is destructive.
   * */
  std::shared_ptr<Message> getMessage() {
    return queue_->getMessage();
  }

  /**
   * Stores a message in the message queue.
   */
  void receiveMessage(const std::shared_ptr<Message> &msg) {
    queue_->receiveMessage(msg);
  }

  /**
   * Checks if queue has messages.
   */
  bool hasMessages() const {
    return queue_->hasMessages();
  }

private:
  std::string local_name_;
  std::string address_;
  int listen_sockfd_ = -1;
  std::shared_ptr<BlackjackHandshake> handshake_;
  std::shared_ptr<ConnectionRegistry> connection_registry_;
  std::shared_ptr<MessageQueue> queue_;
  std::shared_ptr<MessageFactory> message_factory_;
};
