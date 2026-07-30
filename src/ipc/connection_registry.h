#pragma once

#include "ipc/connection.h"
#include "subsystem/message/message_factory.h"
#include <cassert>
#include <map>
#include <memory>
#include <poll.h>
#include <string>
#include <unistd.h>
#include <vector>

class ConnectionRegistry {
public:
  ConnectionRegistry(const std::shared_ptr<MessageQueue> &queue,
                     const std::shared_ptr<MessageFactory> &message_factory)
      : queue_(queue), message_factory_(message_factory) {}

  /**
   * Closes all connections
   */
  ~ConnectionRegistry() {
    for (auto &c : connections_) {
      closeConnection(c.first);
    }
  }

  /**
   * Called every tick.
   * Polls the registered connections,
   * */
  void pump() {
    // Make list of fd to poll
    std::vector<pollfd> poll_fds;

    // Check each current connection.
    std::vector<std::string> names;
    for (const auto &kv : connections_) {
      poll_fds.push_back({ kv.second->getSockfd(), POLLIN, 0 });
      names.push_back(kv.first);
    }

    // If none are ready return;
    int ready = poll(poll_fds.data(), poll_fds.size(), 0);
    if (ready <= 0) {
      return;
    }

    // Read data into ready connections buffer
    size_t idx = 0;
    for (size_t i = 0; i < names.size(); i++, idx++) {
      if (poll_fds[idx].revents & POLLIN) {
        connections_[names[i]]->pump();
      }
    }
  }

  /**
   * Registers a connection and places seed_buffer data in the connection buffer.
   * This is so excess bytes that were read during a handshake are not lost.
   */
  void registerConnection(const std::string &name, int sockfd, const std::string &seed_buffer) {
    std::shared_ptr<Connection> conn = std::make_shared<Connection>(name, sockfd, queue_, message_factory_);
    if (!seed_buffer.empty()) {
      conn->appendToBuffer(seed_buffer, seed_buffer.size());
    }
    connections_[name] = conn;
  }

  /**
   * Closes a connection, if found
   */
  void closeConnection(const std::string &name) {
    auto it = connections_.find(name);
    if (it != connections_.end()) {
      close(connections_[name]->getSockfd());
      connections_.erase(it);
    }
  }

  /**
   * Returns true if a connection is registered under the given name
   */
  bool findConnection(const std::string &name) {
    return connections_.find(name) != connections_.end();
  }

  /**
   * Returns the connection registered under the given name
   */
  std::shared_ptr<Connection> getConnection(const std::string &name) {
    auto conn_it = connections_.find(name);
    if (conn_it != connections_.end()) {
      return connections_[name];
    }
    assert(false && "Must not get connection that is not registered!");
  }

private:
  std::map<std::string, std::shared_ptr<Connection>> connections_;
  std::shared_ptr<MessageQueue> queue_;
  std::shared_ptr<MessageFactory> message_factory_;
};
