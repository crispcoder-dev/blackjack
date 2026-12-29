#pragma once

#include "bjlogger.h"
#include "ipc/connection.h"
#include "test/config_test_util.h"
#include "test/test.h"
#include "test/unit/ipc/ipc_test_util.h"
#include <memory>
#include <string>

// A frame that cannot be decoded, or whose kind the factory rejects, does not
// stop the frames after it from being delivered. An undecodable frame is logged
// once as an error. The log is shared and append-only, so the test counts the
// matching lines before and after.
class ConnectionSkipsBadFrameAndDeliversNextTest : public Test {
public:
  std::string getName() const override {
    return "ConnectionSkipsBadFrameAndDeliversNext";
  }

  bool run() override {
    return emptyPayloadCase() && unknownKindCase();
  }

private:
  bool emptyPayloadCase() {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    const std::string peer = "SkipBadFramePeer";
    const std::string line = "Connection " + peer + ": failed to decode frame";
    auto queue = std::make_shared<MessageQueue>();
    Connection conn(peer, sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());

    int before = ipctest::CountOccurrences(testutil::ReadFile("logs/unit_test.log"), line);

    // An empty payload fails to decode.
    std::string bad;
    MessageFramer::insertFrame("", bad);
    conn.appendToBuffer(bad + ipctest::FrameWithBody("good"));
    conn.deliverBuffered();

    int after = ipctest::CountOccurrences(testutil::ReadFile("logs/unit_test.log"), line);

    if (!queue->hasMessages() || queue->getMessage()->getBody() != "good" || queue->hasMessages()) {
      return false;
    }
    return after - before == 1;
  }

  bool unknownKindCase() {
    ipctest::SocketPair sockets;
    if (!sockets.ok()) {
      return false;
    }
    auto queue = std::make_shared<MessageQueue>();
    Connection conn("SkipUnknownKindPeer", sockets.local(), queue, std::make_shared<ipctest::TestMessageFactory>());

    conn.appendToBuffer(ipctest::FrameWithUnknownKind() + ipctest::FrameWithBody("good"));
    conn.deliverBuffered();

    if (!queue->hasMessages() || queue->getMessage()->getBody() != "good") {
      return false;
    }
    return !queue->hasMessages();
  }
};
