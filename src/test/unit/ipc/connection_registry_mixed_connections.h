#pragma once

#include "ipc/connection_registry.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <map>
#include <memory>
#include <string>

// One registry pump() handles a connection with only seeded data and a
// connection with only data on the wire, and delivers both messages.
class ConnectionRegistryMixedSeededAndLiveConnectionsTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionRegistryMixedSeededAndLiveConnections";
  }

  bool run() override {
    ipctest::SocketPair seeded;
    ipctest::SocketPair live;
    if (!seeded.ok() || !live.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    ConnectionRegistry registry(queue, std::make_shared<ipctest::TestMessageFactory>());

    // The registry closes the local ends from here on.
    registry.registerConnection("Seeded", seeded.releaseLocal(), ipctest::FrameWithBody("from seed"));
    registry.registerConnection("Live", live.releaseLocal(), "");
    registry.getConnections("Seeded")[0]->setNonBlocking();
    registry.getConnections("Live")[0]->setNonBlocking();

    if (!live.writeToPeer(ipctest::FrameWithBody("from wire"))) {
      return false;
    }
    registry.pump();

    std::map<std::string, std::string> bodies_by_sender;
    while (queue->hasMessages()) {
      std::shared_ptr<Message> msg = queue->getMessage();
      bodies_by_sender[msg->getSender()] = msg->getBody();
    }
    return bodies_by_sender.size() == 2 && bodies_by_sender["Seeded"] == "from seed" &&
           bodies_by_sender["Live"] == "from wire";
  }
};
