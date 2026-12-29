#pragma once

#include "ipc/connection_registry.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// A message seeded into a registered connection is delivered by the registry's
// pump() even though no new bytes arrive on the socket, and only once.
class ConnectionRegistryDeliversSeededMessageWithoutNewBytesTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionRegistryDeliversSeededMessageWithoutNewBytes";
  }

  bool run() override {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    ConnectionRegistry registry(queue, std::make_shared<ipctest::TestMessageFactory>());

    // The registry closes the local end from here on.
    registry.registerConnection("Interface", sockets.releaseLocal(), ipctest::FrameWithBody("q"));
    registry.getConnections("Interface")[0]->setNonBlocking();

    registry.pump();
    if (!queue->hasMessages()) {
      return false;
    }
    std::shared_ptr<Message> msg = queue->getMessage();
    if (msg->getBody() != "q" || msg->getSender() != "Interface") {
      return false;
    }

    registry.pump();
    return !queue->hasMessages();
  }
};
