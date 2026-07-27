#pragma once

#include "bjlogger.h"
#include "connection.h"
#include "message.h"
#include "message_codec.h"
#include "message_factory.h"
#include "message_queue.h"
#include <arpa/inet.h>
#include <cassert>
#include <chrono>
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

class UNIXSocketServer {
public:
  UNIXSocketServer(const std::string &name,
                   const std::string &address,
                   const std::shared_ptr<MessageFactory> &message_factory)
      : name_(name), address_(address), message_factory_(message_factory) {
    assert(address != "" && "address must not be empty");

    queue_ = std::make_shared<MessageQueue>();

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: unlinking " + address_);
    // Unlink address if it is in use from a previous run.
    unlink(address_.c_str());
    listen_sockfd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_sockfd_ == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to create socket");
      throw std::runtime_error("UNIXSocketServer: failed to create socket");
    }

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: constructing sun path " + address_);
    // Construct sun_path for use with unix socket
    struct sockaddr_un server_sockaddr;
    memset(&server_sockaddr, 0, sizeof(struct sockaddr_un));
    server_sockaddr.sun_family = AF_UNIX;
    strncpy(server_sockaddr.sun_path, address.c_str(), sizeof(server_sockaddr.sun_path) - 1);

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: binding to socket");
    // Bind socket to address
    if (bind(listen_sockfd_, (struct sockaddr *)&server_sockaddr, sizeof(struct sockaddr_un)) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to bind socket");
    }

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: listening for connection");
    // Listen for socket connections
    if (listen(listen_sockfd_, 5) == -1) {
      close(listen_sockfd_);
      unlink(server_sockaddr.sun_path);
      throw std::runtime_error("UNIXSocketServer: failed to listen on socket");
    }

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: setting nonblocking on listen_sockfd_");
    // Set listen socket file descriptor to non blocking mode
    setNonBlocking(listen_sockfd_);
  }

  /**
   * Destructor clears connections and closes socket and unlinks address.
   */
  ~UNIXSocketServer() {
    for (const auto &c : conn_registry_) {
      close(c.second->getSockfd());
    }
    for (const auto &p : pending_) {
      close(p.first);
    }

    if (listen_sockfd_ != -1) {
      close(listen_sockfd_);
      unlink(address_.c_str());
    }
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
    logger.LOG(bjlogger::INFO, "UNIXSocketServer: sending " + msg->getName() + " to " + recipient);
    auto remote_it = conn_registry_.find(recipient);
    if (remote_it == conn_registry_.end()) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: no receiver registered for recipient '" + recipient + "'");
      return;
    }

    writeFrame(remote_it->second->getSockfd(), MessageCodec::encodeMessage(msg));
  }

  /**
   * Called every tick.
   * Polls the listen socket, every pending (not-yet-identified) connection,
   * and every registered client connection. Never blocks: a peer that's slow
   * to send its handshake just stays pending until a later pump() call
   * completes it, instead of stalling this one.
   * */
  void pump() {
    evictStalePendingConnections();
    std::vector<pollfd> poll_fds;
    poll_fds.push_back({ listen_sockfd_, POLLIN, 0 });

    std::vector<int> pending_fds;
    for (const auto &kv : pending_) {
      poll_fds.push_back({ kv.first, POLLIN, 0 });
      pending_fds.push_back(kv.first);
    }

    std::vector<std::string> names;
    for (const auto &kv : conn_registry_) {
      poll_fds.push_back({ kv.second->getSockfd(), POLLIN, 0 });
      names.push_back(kv.first);
    }

    int ready = poll(poll_fds.data(), poll_fds.size(), 0);
    if (ready <= 0) {
      return;
    }

    size_t idx = 0;
    if (poll_fds[idx].revents & POLLIN) {
      acceptConnection();
    }
    idx++;

    for (size_t i = 0; i < pending_fds.size(); i++, idx++) {
      if (poll_fds[idx].revents & POLLIN) {
        advanceHandshake(pending_fds[i]);
      }
    }

    for (size_t i = 0; i < names.size(); i++, idx++) {
      if (poll_fds[idx].revents & POLLIN) {
        readFromClient(names[i]);
      }
    }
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
  // A socket that's been accept()-ed but hasn't finished identifying itself
  // yet. Handshake wire format: [1-byte name length][name bytes].
  struct PendingHandshake {
    std::string buffer;
    std::chrono::steady_clock::time_point accepted_at;
  };

  static const size_t MAX_HANDSHAKE_BYTES = 256;  // far more than any real name needs
  static const int HANDSHAKE_TIMEOUT_SECONDS = 5; // evict peers that never finish

  static void setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
  }

  /**
   * Accepts every pending connection currently waiting in the backlog.
   * Never reads from them here - just marks each one pending until its
   * handshake bytes actually arrive, so a slow or silent peer can never
   * block this or any other connection.
   */
  void acceptConnection() {
    while (true) {
      int client_sockfd = accept(listen_sockfd_, nullptr, nullptr);
      if (client_sockfd == -1) {
        break; // no more pending connections right now
      }

      setNonBlocking(client_sockfd);
      pending_[client_sockfd] = PendingHandshake{ "", std::chrono::steady_clock::now() };
    }
  }

  /**
   * Reads whatever handshake bytes are currently available for one pending
   * socket. Promotes it to conn_registry_ once a full name has arrived,
   * however many pump() calls that takes. Any bytes received past the
   * handshake (e.g. a message sent immediately after connecting) are
   * preserved into the new connection's own buffer, not discarded.
   */
  void advanceHandshake(int fd) {
    logger.LOG(bjlogger::INFO, "UNIXSocketServer: performing handshake");
    auto it = pending_.find(fd);
    if (it == pending_.end()) {
      return;
    }

    char buf[64];
    while (true) {
      ssize_t n = read(fd, buf, sizeof(buf));
      if (n > 0) {
        it->second.buffer.append(buf, n);
        continue;
      }
      if (n == 0) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: connection closed during handshake");
        close(fd);
        pending_.erase(it);
        return;
      }
      break; // no more data right now
    }

    if (it->second.buffer.size() > MAX_HANDSHAKE_BYTES) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: handshake exceeded max size, rejecting");
      close(fd);
      pending_.erase(it);
      return;
    }

    const std::string &buffer = it->second.buffer;
    if (buffer.size() < 1) {
      return; // haven't even received the length byte yet
    }

    uint8_t name_len = (uint8_t)buffer[0];
    if (buffer.size() < (size_t)(1 + name_len)) {
      return; // length known, name isn't fully here yet
    }

    std::string name = buffer.substr(1, name_len);
    std::string leftover = buffer.substr(1 + name_len);
    pending_.erase(it);

    // Verify client name
    if (!(name == "Player" || name == "Game" || name == "CLI" || name == "GUI")) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: bad client name '" + name + "', connection rejected");
      close(fd);
      return;
    }

    std::shared_ptr<Connection> conn = std::make_shared<Connection>(name, fd);
    if (!leftover.empty()) {
      conn->appendToBuffer(leftover.data(), leftover.size());
    }
    conn_registry_[name] = conn;

    logger.LOG(bjlogger::INFO, "UNIXSocketServer: " + name + " connected");
  }

  /**
   * Evicts any pending connection that never finished its handshake within
   * HANDSHAKE_TIMEOUT_SECONDS, so a stalled or malicious peer can't hold a
   * slot forever.
   */
  void evictStalePendingConnections() {
    auto now = std::chrono::steady_clock::now();
    for (auto it = pending_.begin(); it != pending_.end();) {
      auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - it->second.accepted_at).count();
      if (elapsed >= HANDSHAKE_TIMEOUT_SECONDS) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: evicting connection, handshake never completed");
        close(it->first);
        it = pending_.erase(it);
      } else {
        ++it;
      }
    }
  }

  void readFromClient(const std::string &name) {
    // Find client connection, stop reading if not found
    auto it = conn_registry_.find(name);
    if (it == conn_registry_.end()) {
      return;
    }

    // Read until no bytes received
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
        conn_registry_.erase(it);
        return;
      }
      break;
    }

    // Extract, decode, and deliver all received frames to the local queue.
    // A malformed or misaddressed frame is logged and skipped - it must not
    // stop the remaining, valid frames already sitting in the buffer from
    // being processed this same tick.
    std::string payload;
    while (conn->extractFrame(payload)) {
      MessageCodec::DecodedFrame frame;
      if (!decodeFrame(payload, frame)) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: malformed frame, dropping");
        continue;
      }

      if (frame.recipient != name_) {
        logger.LOG(bjlogger::ERROR, "UNIXSocketServer: msg not addressed to this server");
        continue;
      }

      std::shared_ptr<Message> msg;
      try {
        msg = message_factory_->create(frame.kind, frame.recipient, frame.body);
      } catch (const std::exception &e) {
        logger.LOG(bjlogger::ERROR, std::string("UNIXSocketServer: ") + e.what());
        continue;
      }

      receiveMessage(msg);
    }
  }

  /**
   * Sends a frame over the socket.
   */
  void writeFrame(int sockfd, const std::string &payload) {
    logger.LOG(bjlogger::INFO, "UNIXSocketServer: writing frame");
    uint32_t len = htonl((uint32_t)payload.size());
    if (write(sockfd, &len, sizeof(len)) == -1 ||
        write(sockfd, payload.data(), payload.size()) == -1) {
      logger.LOG(bjlogger::ERROR, "UNIXSocketServer: failed to write frame");
    }
  }

  std::string name_;
  std::string address_;
  int listen_sockfd_ = -1;
  std::map<int, PendingHandshake> pending_;                          // accepted, not yet identified
  std::map<std::string, std::shared_ptr<Connection>> conn_registry_; // remote clients, by name
  std::shared_ptr<MessageFactory> message_factory_;
  std::shared_ptr<MessageQueue> queue_;
};
