#pragma once

#include "unit_test/game/game_test.h"
#include "unit_test/game/game_test_harness.h"
#include <memory>
#include <queue>

class ScriptedGameTest : public GameTest {
public:
  ScriptedGameTest(const std::shared_ptr<Deck> &deck) {
    failed_ = false;
    harness_ = std::make_shared<GameTestHarness>();
    harness_->setupGame(deck);
  }

  bool run() override {
    while (!msg_seq_.empty() && !failed_) {
      // Send messages
      harness_->send(msg_seq_.front());
      msg_seq_.pop();

      // Consume responses
      auto resp_msgs = harness_->drainPlayerQueue();
      for (const auto &msg : resp_msgs) {
        if (resp_seq_.empty()) {
          logger.LOG(bjlogger::ERROR, getName() + " extraneous message " + msg->getName() + " received");
          failed_ = true;
          break;
        }

        if (msg->kind() == resp_seq_.front()->kind()) {
          resp_seq_.pop(); // Correct message received, pop queue
        } else {
          logger.LOG(bjlogger::ERROR, getName() + " unexpected message " + msg->getName() + " received");
          failed_ = true;
          break;
        }
      }
    }

    // If we didn't receive all expected messages, test failed.
    if (!resp_seq_.empty()) {
      failed_ = true;
    }

    return !failed_;
  }

protected:
  /**
   * Adds a message to send to the target subsystem.
   */
  void addMessage(const std::shared_ptr<Message> &msg) {
    msg_seq_.push(msg);
  }

  /**
   * Adds a response message to the test.
   */
  void addResponseMessage(const std::shared_ptr<Message> &resp_msg) {
    resp_seq_.push(resp_msg);
  }

private:
  std::shared_ptr<GameTestHarness> harness_;
  std::queue<std::shared_ptr<Message>> msg_seq_;
  std::queue<std::shared_ptr<Message>> resp_seq_;
  bool failed_;
};
