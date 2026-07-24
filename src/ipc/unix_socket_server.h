#pragma once

#include "bjlogger.h"
#include "connection.h"
#include "message_sender.h"
#include "stdlib.h"
#include "sys/socket.h"
#include "sys/un.h"
#include "unistd.h"
#include <cassert>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

class UNIXSocketServer : public MessageSender {
public:
  UNIXSocketServer(const std::string &address) {
    assert(address != "" && "address must not be empty");
    address_ = address;
    // Unlink address if it is in use from a previous run.
    unlink(address_.c_str());
    if ((sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
      logger.LOG(bjlogger::ERROR, "failed to create unix socket");
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }

    // Define socket address struct
    struct sockaddr_un server_sockaddr;
    memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
    server_sockaddr.sun_family = AF_UNIX;
    strncpy(server_sockaddr.sun_path, address.c_str(), sizeof(server_sockaddr.sun_path) - 1);

    // Bind address to socket
    if (bind(sockfd_, (struct sockaddr *)&server_sockaddr, sizeof(struct sockaddr_un)) == -1) {
      close(sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }

    // listen for connections
    if (listen(sockfd_, 5) == -1) {
      close(sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }
  }

  ~UNIXSocketServer() override {
    for (const auto &c : registry_) {
      close(c.second->getSockfd());
    }

    if (sockfd_ != -1) {
      close(sockfd_);
      unlink(address_.c_str());
    }
  }

  std::string getAddress() {
    return address_;
  }

  int getSockfd() {
    return sockfd_;
  }

  // clients are registered in acceptConnection...
  void registerReceiver(std::shared_ptr<MessageReceiver> m) override {
  }

  void acceptConnection() {
    int clientSockfd = accept(sockfd_, nullptr, nullptr);
    if (clientSockfd == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer::accept failed.");
      return;
    }

    char buffer[256];
    long n = read(clientSockfd, buffer, sizeof(buffer));
    if (n <= 0) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to read client identification.");
      close(clientSockfd);
      return;
    }

    std::string name(buffer, n);
    if (!(name == "Player" || name == "Game" || name == "CLI" || name == "GUI")) {
      logger.LOG(bjlogger::ERROR, "Bad client name, connection rejected");
      close(clientSockfd);
      return;
    }

    std::shared_ptr<Connection> conn = std::make_shared<Connection>(name, clientSockfd);
    registry_[conn->getName()] = conn;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) override {
    logger.LOG(bjlogger::INFO, "MessageSender::Routing message " + msg->getName() + " to " + msg->getRecipient());
    logger.LOG(bjlogger::INFO, msg->getBody());

    auto it = registry_.find(msg->getRecipient());
    if (it == registry_.end()) {
      logger.LOG(bjlogger::ERROR,
                 "MessageSender: no receiver registered for recipient '" + msg->getRecipient() + "'");
      return;
    }

    std::string bytes = msg->getName() + ":" + msg->getBody();
    if (write(it->second->getSockfd(), bytes.c_str(), bytes.length()) == -1) {
      logger.LOG(bjlogger::ERROR,
                 "MessageSender::Failed to write message " + msg->getName() + " to " + msg->getRecipient());
    }
  }

private:
  std::string address_;
  int sockfd_;
  std::map<std::string, std::shared_ptr<Connection>> registry_;
};
