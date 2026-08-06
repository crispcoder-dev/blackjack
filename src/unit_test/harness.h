#pragma once

#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "engine/message/queue.h"
#include "engine/message/receiver.h"
#include "engine/message/sender.h"
#include "engine/single_process/message/sender.h"
#include "engine/subsystem.h"
#include <functional>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class TestHarness {
public:
  virtual ~TestHarness() {}

  /**
   * Sends a message to the subsystem, returns the captured output
   * of the subsystem if any.
   */
  std::string send(const std::shared_ptr<Message> &msg) {
    return captureStdout([&] {
      sender_->sendMessage(msg);
      target_->processAllMessages();
    });
  }

  /**
   * Injects a line of input into the subsystem input handler if there is one.
   * Returns the output of the subsystem if any.
   */
  virtual std::string submitLine(const std::string &line) {
    return ""; // no-op harnesses produce no output
  }

  /**
   * Returns the messages that were received by the harness from the target.
   */
  std::vector<std::shared_ptr<Message>> drainQueue(const std::string &peer_name) {
    std::vector<std::shared_ptr<Message>> drained;
    auto it = peer_queues_.find(peer_name);
    if (it == peer_queues_.end()) {
      return drained;
    }
    while (it->second->hasMessages()) {
      drained.push_back(it->second->getMessage());
    }
    return drained;
  }

  /**
   * Searches a collection of messages for a specific kind.
   * Returns true if found.
   */
  bool containsKind(const std::vector<std::shared_ptr<Message>> &msgs, MessageKind kind) {
    for (const auto &m : msgs) {
      if (m->kind() == kind) {
        return true;
      }
    }
    return false;
  }

  /**
   * Empty by default, only state-machine-driven harnesses override this.
   */
  virtual std::string currentStateName() const {
    return "";
  }

protected:
  /**
   * Creates a message sender that mimics the target subsystem's peers.
   */
  void setupSender(const std::vector<std::string> &peer_names) {
    sender_ = std::make_shared<SingleProcessMessageSender>();
    for (const auto &name : peer_names) {
      auto queue = std::make_shared<MessageQueue>(name);
      sender_->registerReceiver(queue);
      peer_queues_[name] = queue;
    }
  }

  /**
   * Attach a target subsystem to test and its receiver so the harness can send it messages.
   */
  void attachTarget(const std::shared_ptr<Subsystem> &target,
                    const std::shared_ptr<MessageReceiver> &target_receiver) {
    target_ = target;
    sender_->registerReceiver(target_receiver);
  }

  /**
   * Grabs the data in stdout buffer after subsytem processes a message.
   */
  std::string captureStdout(const std::function<void()> &fn) {
    std::ostringstream captured;
    std::streambuf *old_buf = std::cout.rdbuf(captured.rdbuf());
    fn();
    std::cout.rdbuf(old_buf);
    return captured.str();
  }

  std::shared_ptr<Subsystem> target_;
  std::shared_ptr<MessageSender> sender_;
  std::map<std::string, std::shared_ptr<MessageQueue>> peer_queues_;
};
