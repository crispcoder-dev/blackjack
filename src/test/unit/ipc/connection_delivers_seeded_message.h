#pragma once

#include "ipc/connection.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// A message already in the receive buffer is delivered by deliverBuffered()
// with nothing written to the socket, and carries the peer name as sender.
class ConnectionDeliversSeededMessageTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionDeliversSeededMessage";
  }

  bool run() override {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("Peer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());

    conn.appendToBuffer(ipctest::FrameWithBody("a"));
    conn.deliverBuffered();

    if (!queue->hasMessages()) {
      return false;
    }
    std::shared_ptr<Message> msg = queue->getMessage();
    return msg->getBody() == "a" && msg->getSender() == "Peer" && !queue->hasMessages() &&
           !conn.isMarkedForClose();
  }
};
