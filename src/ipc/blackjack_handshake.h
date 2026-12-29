#pragma once

#include "bjlogger.h"
#include "ipc/connection_registry.h"
#include <chrono>
#include <poll.h>
#include <vector>

class BlackjackHandshake {
public:
  BlackjackHandshake(int listen_sockfd,
                     const std::shared_ptr<ConnectionRegistry> &connection_registry)
      : listen_sockfd_(listen_sockfd),
        connection_registry_(connection_registry) {}

  /**
   * Called every tick.
   * Polls the listen socket and every pending (not-yet-identified) connection,
   * Never blocks: a peer that's slow to send its handshake just stays pending
   * until a later pump() call completes it, instead of stalling this one.
   * A peer that has not sent its name within HANDSHAKE_TIMEOUT_SECONDS is
   * disconnected.
   * */
  void pump() {
    // Drop connections that never sent their name. Done first, and on every
    // call, so it also runs on ticks where no socket has anything to read.
    evictStalePendingConnections();

    // Make list of fd to poll starting with listen sockfd
    std::vector<pollfd> poll_fds;
    poll_fds.push_back({ listen_sockfd_, POLLIN, 0 });

    // Check each pending connection.
    std::vector<int> pending_fds;
    for (const auto &kv : pending_) {
      poll_fds.push_back({ kv.first, POLLIN, 0 });
      pending_fds.push_back(kv.first);
    }

    // If none are ready return.
    int ready = poll(poll_fds.data(), poll_fds.size(), 0);
    if (ready <= 0) {
      return;
    }

    // Accept Connections first.
    size_t idx = 0;
    if (poll_fds[idx].revents & POLLIN) {
      acceptConnection();
    }
    idx++;

    // Advance handshakes
    for (size_t i = 0; i < pending_fds.size(); i++, idx++) {
      if (poll_fds[idx].revents & POLLIN) {
        advanceHandshake(pending_fds[i]);
      }
    }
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
        break;
      }

      int flags = fcntl(client_sockfd, F_GETFL, 0);
      fcntl(client_sockfd, F_SETFL, flags | O_NONBLOCK);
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
    logger.LOG(bjlogger::INFO, "Handshake: advancing handshake");
    auto it = pending_.find(fd);
    if (it == pending_.end()) {
      return;
    }

    // Read bytes from connection until enough have been accumulated to identify the
    // sender. If too many bytes are read they are restored the connection buffer at
    // the end.
    char buf[64];
    while (true) {
      ssize_t n = read(fd, buf, sizeof(buf));
      if (n > 0) {
        it->second.buffer.append(buf, n);
        continue;
      }
      if (n == 0) {
        logger.LOG(bjlogger::ERROR, "Handshake: connection closed during handshake");
        close(fd);
        pending_.erase(it);
        return;
      }
      break;
    }

    // If too many bytes have been read this must be a bad connection/client.
    if (it->second.buffer.size() > MAX_HANDSHAKE_BYTES) {
      logger.LOG(bjlogger::ERROR, "Handshake: handshake exceeded max size, rejecting");
      close(fd);
      pending_.erase(it);
      return;
    }

    // Need first byte to get peer name length
    const std::string &buffer = it->second.buffer;
    if (buffer.size() < 1) {
      return;
    }

    // Need name_len + 1 bytes to get peer name.
    uint8_t name_len = (uint8_t)buffer[0];
    if (buffer.size() < (size_t)(1 + name_len)) {
      return;
    }

    std::string peer_name = buffer.substr(1, name_len);
    std::string leftover = buffer.substr(1 + name_len);
    pending_.erase(it);

    // Only accept connection from expected clients
    if (!(peer_name == "Player" || peer_name == "Game" || peer_name == "Interface")) {
      logger.LOG(bjlogger::ERROR, "Handshake: bad client name '" + peer_name + "', connection rejected");
      close(fd);
      return;
    }

    // Save connection and pass along excess bytes that were read.
    connection_registry_->registerConnection(peer_name, fd, leftover);
    logger.LOG(bjlogger::INFO, "Handshake: " + peer_name + " connected");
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
        logger.LOG(bjlogger::ERROR, "Handshake: evicting connection, handshake never completed");
        close(it->first);
        it = pending_.erase(it);
      } else {
        ++it;
      }
    }
  }

private:
  struct PendingHandshake {
    std::string buffer;
    std::chrono::steady_clock::time_point accepted_at;
  };

  int listen_sockfd_ = -1;
  static const size_t MAX_HANDSHAKE_BYTES = 256;
  static const int HANDSHAKE_TIMEOUT_SECONDS = 5;
  std::shared_ptr<ConnectionRegistry> connection_registry_;
  std::map<int, PendingHandshake> pending_;
};
