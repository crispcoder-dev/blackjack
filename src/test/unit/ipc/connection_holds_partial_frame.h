#pragma once

#include "ipc/connection.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// A partial frame stays in the buffer and nothing is queued. This holds both
// when fewer than the 4 length-prefix bytes have arrived and when the prefix is
// complete but the payload is not. Once the rest arrives the message is
// delivered.
class ConnectionHoldsPartialFrameTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionHoldsPartialFrame";
  }

  bool run() override {
    // Split points: inside the length prefix, and inside the payload.
    const size_t splits[] = { 2, 6 };
    for (size_t split : splits) {
      if (!runWithSplit(split)) {
        return false;
      }
    }
    return true;
  }

private:
  bool runWithSplit(size_t split) {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("Peer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());

    std::string frame = ipctest::FrameWithBody("whole");
    if (split >= frame.size()) {
      return false;
    }

    conn.appendToBuffer(frame.substr(0, split));
    conn.deliverBuffered();
    if (queue->hasMessages()) {
      return false;
    }

    conn.appendToBuffer(frame.substr(split));
    conn.deliverBuffered();
    if (!queue->hasMessages() || queue->getMessage()->getBody() != "whole") {
      return false;
    }
    return !queue->hasMessages();
  }
};
