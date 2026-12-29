#pragma once

#include "ipc/connection.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// pump() delivers the message that was already buffered and the one it reads
// from the socket, buffered one first.
class ConnectionPumpDeliversBufferedThenReadsSocketTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionPumpDeliversBufferedThenReadsSocket";
  }

  bool run() override {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("Peer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());
    conn.setNonBlocking();

    conn.appendToBuffer(ipctest::FrameWithBody("seed"));
    if (!sockets.writeToPeer(ipctest::FrameWithBody("wire"))) {
      return false;
    }
    conn.pump();

    const char *expected[] = { "seed", "wire" };
    for (const char *body : expected) {
      if (!queue->hasMessages() || queue->getMessage()->getBody() != body) {
        return false;
      }
    }
    return !queue->hasMessages();
  }
};
