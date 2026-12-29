#pragma once

#include "engine/message/factory.h"
#include "ipc/connection.h"
#include <algorithm>
#include <cassert>
#include <cstdlib>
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
    for (const auto &kv : connections_) {
      for (auto &c : kv.second) {
        close(c->getSockfd());
      }
    }
  }

  /**
   * Called every tick.
   * Polls the registered connections,
   * */
  void pump() {
    // Clear disconnected clients from registry
    for (auto &kv : connections_) {
      auto &conns = kv.second;
      conns.erase(
          std::remove_if(conns.begin(), conns.end(),
                         [](const std::shared_ptr<Connection> &c) {
                           if (c->isMarkedForClose()) {
                             close(c->getSockfd());
                             return true;
                           }
                           return false;
                         }),
          conns.end());
      for (auto &c : kv.second) {
        if (c->isMarkedForClose()) {
          close(c->getSockfd());
        }
      }
    }

    // Make list of fd to poll
    std::vector<pollfd> poll_fds;

    // Check each current connection.
    std::vector<std::string> names;
    for (const auto &kv : connections_) {
      for (const auto &c : kv.second) {
        poll_fds.push_back({ c->getSockfd(), POLLIN, 0 });
      }
      names.push_back(kv.first);
    }

    int ready = poll(poll_fds.data(), poll_fds.size(), 0);

    // Read from the connections that have new bytes. The others are still
    // checked for messages already in their buffer: bytes read together with
    // the handshake are placed there, and no new bytes may follow them.
    size_t idx = 0;
    for (size_t i = 0; i < names.size(); i++) {
      for (const auto &c : connections_[names[i]]) {
        if (ready > 0 && (poll_fds[idx].revents & POLLIN)) {
          c->pump();
        } else {
          c->deliverBuffered();
        }
        idx++;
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
      conn->appendToBuffer(seed_buffer);
    }
    connections_[name].push_back(conn);
  }

  /**
   * Closes all connections associated with a name, if found
   */
  void closeConnection(const std::string &name) {
    auto it = connections_.find(name);
    if (it != connections_.end()) {
      for (auto &c : it->second) {
        close(c->getSockfd());
      }
      connections_.erase(it);
    }
  }

  /**
   * Returns true if a connection is registered under the given name
   */
  bool findConnection(const std::string &name) {
    auto it = connections_.find(name);
    return it != connections_.end() && !it->second.empty();
  }

  /**
   * Returns all connections registered under the given name
   */
  const std::vector<std::shared_ptr<Connection>> &getConnections(const std::string &name) {
    auto conn_it = connections_.find(name);
    if (conn_it != connections_.end()) {
      return connections_[name];
    }
    assert(false && "Must not get connection that is not registered!");
    std::abort(); // assert is compiled out under NDEBUG
  }

private:
  std::map<std::string, std::vector<std::shared_ptr<Connection>>> connections_;
  std::shared_ptr<MessageQueue> queue_;
  std::shared_ptr<MessageFactory> message_factory_;
};
