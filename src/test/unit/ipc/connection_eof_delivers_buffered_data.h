#pragma once

#include "ipc/connection.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// When the peer writes a full frame and then closes, pump() still delivers the
// message and marks the connection for close.
class ConnectionEofDeliversBufferedDataAndMarksCloseTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionEofDeliversBufferedDataAndMarksClose";
  }

  bool run() override {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("Peer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());
    conn.setNonBlocking();

    if (!sockets.writeToPeer(ipctest::FrameWithBody("last"))) {
      return false;
    }
    sockets.closePeer();
    conn.pump();

    if (!queue->hasMessages() || queue->getMessage()->getBody() != "last") {
      return false;
    }
    return conn.isMarkedForClose();
  }
};
