#pragma once

#include "bjlogger.h"
#include "connection.h"
#include "message.h"
#include "message_codec.h"
#include "message_factory.h"
#include "message_receiver.h"
#include "message_sender.h"
#include <arpa/inet.h>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <map>
#include <memory>
#include <poll.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <vector>

// The server owns the listening socket for one process (e.g. Game) and acts
// as the routing hub: any client that connects (Player, CLI, ...) can send a
// message to any other connected client, or to this process itself, by name.
// Non-blocking throughout - call pump() once per tick, the same way
// UNIXSocketClient::pump() is called.
class UNIXSocketServer : public MessageSender {
public:
  UNIXSocketServer(const std::string &address,
                   const std::shared_ptr<MessageFactory> &message_factory)
      : address_(address), message_factory_(message_factory) {
    assert(address != "" && "address must not be empty");

    // Unlink address if it is in use from a previous run.
    unlink(address_.c_str());

    if ((listen_sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to create socket");
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }

    struct sockaddr_un server_sockaddr;
    memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
    server_sockaddr.sun_family = AF_UNIX;
    strncpy(server_sockaddr.sun_path, address.c_str(), sizeof(server_sockaddr.sun_path) - 1);

    if (bind(listen_sockfd_, (struct sockaddr *)&server_sockaddr, sizeof(struct sockaddr_un)) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to bind socket");
    }

    if (listen(listen_sockfd_, 5) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to listen on socket");
    }

    // Non-blocking so pump() never stalls the caller's tick loop - matters
    // even here, since a pending connection can still reset before accept()
    // actually runs.
    int flags = fcntl(listen_sockfd_, F_GETFL, 0);
    fcntl(listen_sockfd_, F_SETFL, flags | O_NONBLOCK);
  }

  ~UNIXSocketServer() override {
    for (const auto &c : registry_) {
      close(c.second->getSockfd());
    }

    if (listen_sockfd_ != -1) {
      close(listen_sockfd_);
      unlink(address_.c_str());
    }
  }

  std::string getAddress() const {
    return address_;
  }

  // Registers a receiver living in this same process (e.g. Game's own
  // queue). Messages addressed to its name are delivered directly - never
  // touch a socket.
  void registerReceiver(std::shared_ptr<MessageReceiver> m) override {
    local_receivers_[m->getName()] = m;
  }

  // Sends a message this process constructed locally. Routes to a local
  // receiver if the recipient is this process itself; otherwise encodes and
  // writes it to the matching connected client.
  void sendMessage(const std::shared_ptr<Message> &msg) override {
    const std::string &recipient = msg->getRecipient();

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: sending " + msg->getName() + " to " + recipient);

    auto local_it = local_receivers_.find(recipient);
    if (local_it != local_receivers_.end()) {
      local_it->second->receiveMessage(msg);
      return;
    }

    auto remote_it = registry_.find(recipient);
    if (remote_it == registry_.end()) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: no receiver registered for recipient '" + recipient + "'");
      return;
    }

    writeFrame(remote_it->second->getSockfd(), encodeMessage(msg));
  }

  // Call once per tick. Never blocks: accepts a pending connection if there
  // is one, then drains and decodes whatever bytes are available on each
  // connected client, routing every decoded message the same way
  // sendMessage() routes a locally-constructed one.
  void pump() {
    std::vector<pollfd> poll_fds;
    std::vector<std::string> names; // parallel to poll_fds; index 0 (listen socket) unused
    poll_fds.push_back({ listen_sockfd_, POLLIN, 0 });
    names.push_back("");

    for (const auto &kv : registry_) {
      poll_fds.push_back({ kv.second->getSockfd(), POLLIN, 0 });
      names.push_back(kv.first);
    }

    int ready = poll(poll_fds.data(), poll_fds.size(), 0); // 0 timeout: never blocks
    if (ready <= 0) {
      return;
    }

    if (poll_fds[0].revents & POLLIN) {
      acceptConnection();
    }

    for (size_t i = 1; i < poll_fds.size(); ++i) {
      if (poll_fds[i].revents & POLLIN) {
        readFromClient(names[i]);
      }
    }
  }

private:
  void acceptConnection() {
    int client_sockfd = accept(listen_sockfd_, nullptr, nullptr);
    if (client_sockfd == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: accept failed");
      return;
    }

    // Handshake: the client sends its own name right after connecting.
    uint8_t name_len;
    if (read(client_sockfd, &name_len, sizeof(name_len)) <= 0) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to read client identification");
      close(client_sockfd);
      return;
    }

    std::string name;
    char buf[256];
    while (name.size() < name_len) {
      long n = read(client_sockfd, buf, name_len - name.size());
      if (n <= 0) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to read client identification");
        close(client_sockfd);
        return;
      }
      name.append(buf, n);
    }

    if (!(name == "Player" || name == "Game" || name == "CLI" || name == "GUI")) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: bad client name '" + name + "', connection rejected");
      close(client_sockfd);
      return;
    }

    std::shared_ptr<Connection> conn = std::make_shared<Connection>(name, client_sockfd);
    conn->setNonBlocking();
    registry_[name] = conn;

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: " + name + " connected");
  }

  void readFromClient(const std::string &name) {
    auto it = registry_.find(name);
    if (it == registry_.end()) {
      return; // connection may already have been dropped earlier this same pump()
    }

    std::shared_ptr<Connection> conn = it->second;
    char buffer[4096];
    while (true) {
      ssize_t n = read(conn->getSockfd(), buffer, sizeof(buffer));
      if (n > 0) {
        conn->appendToBuffer(buffer, n);
        continue;
      }
      if (n == 0) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: " + name + " closed connection");
        close(conn->getSockfd());
        registry_.erase(it);
        return;
      }
      break; // EAGAIN/EWOULDBLOCK: no more data right now
    }

    std::string payload;
    while (conn->extractFrame(payload)) {
      routeIncoming(payload);
    }
  }

  // A frame received from one client, destined for either a local receiver
  // or another connected client.
  void routeIncoming(const std::string &payload) {
    DecodedFrame frame;
    if (!decodeFrame(payload, frame)) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: malformed frame, dropping");
      return;
    }

    auto local_it = local_receivers_.find(frame.recipient);
    if (local_it != local_receivers_.end()) {
      std::shared_ptr<Message> msg;
      try {
        msg = message_factory_->create(frame.kind, frame.recipient, frame.body);
      } catch (const std::exception &e) {
        logger.LOG(bjlogger::ERROR, std::string("UNIXSocketServer: ") + e.what());
        return;
      }
      local_it->second->receiveMessage(msg);
      return;
    }

    auto remote_it = registry_.find(frame.recipient);
    if (remote_it == registry_.end()) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: no receiver for recipient '" + frame.recipient + "'");
      return;
    }

    // Already correctly framed as received - just forward the same payload.
    writeFrame(remote_it->second->getSockfd(), payload);
  }

  void writeFrame(int sockfd, const std::string &payload) {
    uint32_t len = htonl((uint32_t)payload.size());
    if (write(sockfd, &len, sizeof(len)) == -1 ||
        write(sockfd, payload.data(), payload.size()) == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to write frame");
    }
  }

  std::string address_;
  int listen_sockfd_ = -1;
  std::shared_ptr<MessageFactory> message_factory_;
  std::map<std::string, std::shared_ptr<Connection>> registry_;             // remote clients, by name
  std::map<std::string, std::shared_ptr<MessageReceiver>> local_receivers_; // in-process receivers, by name
};
