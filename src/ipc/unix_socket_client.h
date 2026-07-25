#pragma once

#include "bjlogger.h"
#include "connection.h"
#include "message_codec.h"
#include "message_factory.h"
#include "message_sender.h"
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

class UNIXSocketClient : public MessageSender {
public:
  UNIXSocketClient(const std::string &name,
                   const std::shared_ptr<MessageFactory> &message_factory)
      : name_(name), message_factory_(message_factory) {}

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

    // Handshake: tell the server who we are. Mirrors the read in
    // UNIXSocketServer::acceptConnection, which expects this before anything else.

    uint8_t name_len = (uint8_t)name_.size();
    if ((write(sockfd, &name_len, sizeof(name_len) == -1)) || (write(sockfd, name_.c_str(), name_.length()) == -1)) {
      close(sockfd);
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: failed to send identification");
      throw std::runtime_error("UNIXSocketClient: failed handshake");
    }

    // Save connection
    conn_ = std::make_shared<Connection>(name_, sockfd);
    conn_->setNonBlocking();
  }

  void registerReceiver(std::shared_ptr<MessageReceiver> m) override {
    local_receiver_ = m;
  }

  void sendMessage(const std::shared_ptr<Message> &msg) override {
    std::string payload = encodeMessage(msg);
    uint32_t len = htonl((uint32_t)payload.size());

    logger.LOG(bjlogger::INFO, "UNIXSocketClient: sending " + msg->getName() + " to " + msg->getRecipient());

    if (write(conn_->getSockfd(), &len, sizeof(len)) == -1 ||
        write(conn_->getSockfd(), payload.data(), payload.size()) == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: failed to write message " + msg->getName());
    }
  }

  // Call once per tick. Drains whatever bytes are currently available on the
  // socket (non-blocking), reassembles complete frames, and delivers decoded
  // messages to whatever receiver was registered via registerReceiver().
  void pump() {
    char buffer[4096];
    while (true) {
      ssize_t n = read(conn_->getSockfd(), buffer, sizeof(buffer));
      if (n > 0) {
        conn_->appendToBuffer(buffer, n);
        continue;
      }
      if (n == 0) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketClient: server closed connection");
      }
      // n == -1 here also covers EAGAIN/EWOULDBLOCK (no more data right now).
      break;
    }

    std::string payload;
    while (conn_->extractFrame(payload)) {
      deliverFrame(payload);
    }
  }

private:
  // Payload layout: [1-byte kind][1-byte recipient length][recipient][body].
  std::string encodeMessage(const std::shared_ptr<Message> &msg) {
    std::string recipient = msg->getRecipient();
    std::string body = msg->getBody();
    uint8_t kind = (uint8_t)msg->kind();
    uint8_t recipient_len = (uint8_t)recipient.size();

    std::string payload;
    payload.push_back((char)kind);
    payload.push_back((char)recipient_len);
    payload.append(recipient);
    payload.append(body);
    return payload;
  }

  void deliverFrame(const std::string &payload) {
    if (payload.size() < 2) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: malformed frame, too short");
      return;
    }

    MessageKind kind = (MessageKind)(uint8_t)payload[0];
    uint8_t recipient_len = (uint8_t)payload[1];
    if (payload.size() < (size_t)(2 + recipient_len)) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: malformed frame, recipient truncated");
      return;
    }

    std::string recipient = payload.substr(2, recipient_len);
    std::string body = payload.substr(2 + recipient_len);

    std::shared_ptr<Message> msg;
    try {
      msg = message_factory_->create(kind, recipient, body);
    } catch (std::exception &e) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: no factory registered for received message kind");
      logger.LOG(bjlogger::ERROR, std::string("UNIXSocketCLient: ") + e.what());
      return;
    }

    if (local_receiver_ && msg) {
      local_receiver_->receiveMessage(msg);
    } else {
      logger.LOG(bjlogger::ERROR, "UNIXSocketClient: no local receiver registered, dropping message");
    }
  }

  std::string name_;
  std::shared_ptr<Connection> conn_;
  std::shared_ptr<MessageReceiver> local_receiver_;
  std::shared_ptr<MessageFactory> message_factory_;
};
