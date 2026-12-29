#pragma once

#include "ipc/connection.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// Several frames in the buffer are all delivered by one deliverBuffered() call,
// in the order they arrived.
class ConnectionDeliversAllFramesInOrderTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionDeliversAllFramesInOrder";
  }

  bool run() override {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("Peer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());

    conn.appendToBuffer(ipctest::FrameWithBody("1") + ipctest::FrameWithBody("2") + ipctest::FrameWithBody("3"));
    conn.deliverBuffered();

    const char *expected[] = { "1", "2", "3" };
    for (const char *body : expected) {
      if (!queue->hasMessages() || queue->getMessage()->getBody() != body) {
        return false;
      }
    }
    return !queue->hasMessages();
  }
};
