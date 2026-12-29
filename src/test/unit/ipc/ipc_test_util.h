#pragma once

#include "engine/message/factory.h"
#include "engine/message/kinds.h"
#include "engine/message/messages/quit.h"
#include "engine/message/messages/restart.h"
#include "ipc/message/codec.h"
#include "ipc/message/framer.h"
#include <memory>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

namespace ipctest {

// Creates Quit and Restart messages and throws for any other kind, the way the
// real factories do.
class TestMessageFactory : public MessageFactory {
public:
  std::shared_ptr<Message> create(MessageKind kind, const std::string &recipient, const std::string &body) override {
    if (kind == engine_msg::Quit) {
      return std::make_shared<QuitMessage>(recipient, body);
    }
    if (kind == engine_msg::Restart) {
      return std::make_shared<RestartMessage>(recipient, body);
    }
    throw std::runtime_error(std::string("unknown message kind ") + kind.name());
  }
};

// Returns a length-prefixed frame holding a Quit message with the given body.
inline std::string FrameWithBody(const std::string &body) {
  std::string payload = MessageCodec::encodeMessage(std::make_shared<QuitMessage>("Recipient", body));
  std::string frame;
  MessageFramer::insertFrame(payload, frame);
  return frame;
}

// Returns a length-prefixed frame whose message kind the test factory rejects.
inline std::string FrameWithUnknownKind() {
  std::string payload;
  std::string kind = "test.unknown";
  payload.push_back((char)(uint8_t)kind.size());
  payload.append(kind);
  payload.push_back((char)0); // empty recipient
  payload.append("x");
  std::string frame;
  MessageFramer::insertFrame(payload, frame);
  return frame;
}

// Number of non-overlapping occurrences of needle in haystack. process_helpers.h
// has the same function but cannot be included in the unit test binary.
inline int CountOccurrences(const std::string &haystack, const std::string &needle) {
  int n = 0;
  for (size_t pos = haystack.find(needle); pos != std::string::npos; pos = haystack.find(needle, pos + needle.size())) {
    ++n;
  }
  return n;
}

// A connected pair of Unix stream sockets. Closes whichever ends it still owns.
// local() is the end given to a Connection, peer() is the other end.
class SocketPair {
public:
  SocketPair() {
    int fds[2] = { -1, -1 };
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, fds) == 0) {
      local_ = fds[0];
      peer_ = fds[1];
    }
  }

  ~SocketPair() {
    closeLocal();
    closePeer();
  }

  SocketPair(const SocketPair &) = delete;
  SocketPair &operator=(const SocketPair &) = delete;

  bool ok() const {
    return local_ >= 0 && peer_ >= 0;
  }

  int local() const {
    return local_;
  }

  int peer() const {
    return peer_;
  }

  // Gives up ownership of the local end, for when a registry closes it.
  int releaseLocal() {
    int fd = local_;
    local_ = -1;
    return fd;
  }

  void closeLocal() {
    if (local_ >= 0) {
      close(local_);
      local_ = -1;
    }
  }

  void closePeer() {
    if (peer_ >= 0) {
      close(peer_);
      peer_ = -1;
    }
  }

  // Writes all of data to the peer end.
  bool writeToPeer(const std::string &data) {
    size_t total = 0;
    while (total < data.size()) {
      ssize_t n = write(peer_, data.data() + total, data.size() - total);
      if (n <= 0) {
        return false;
      }
      total += n;
    }
    return true;
  }

private:
  int local_ = -1;
  int peer_ = -1;
};

} // namespace ipctest
