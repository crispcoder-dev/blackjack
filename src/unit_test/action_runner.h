#pragma once

#include "bjlogger.h"
#include "unit_test/test_harness.h"
#include <memory>
#include <queue>
#include <string>

class ActionRunner {
public:
  ActionRunner(const std::string &response_peer, const std::shared_ptr<TestHarness> &harness)
      : response_peer_(response_peer), harness_(harness) {}

  void addMessage(const std::shared_ptr<Message> &msg,
                  const std::string &expected_output = "",
                  const std::string &expected_state = "") {
    action_seq_.push({ Action::SendMessage, msg, "", expected_output, expected_state });
  }

  void addLine(const std::string &line,
               const std::string &expected_output = "",
               const std::string &expected_state = "") {
    action_seq_.push({ Action::SubmitLine, nullptr, line, expected_output, expected_state });
  }

  void addResponseMessage(const std::shared_ptr<Message> &resp_msg) {
    resp_seq_.push(resp_msg);
  }

  bool run(const std::string &test_name) {
    while (!action_seq_.empty() && !failed_) {
      Action action = action_seq_.front(); // copy -- avoid dangling ref after pop
      action_seq_.pop();

      std::string output;

      if (action.kind == Action::SendMessage) {
        output = harness_->send(action.msg);
      } else {
        output = harness_->submitLine(action.line);
      }

      if (!action.expected_output.empty() && output.find(action.expected_output) == std::string::npos) {
        logger.LOG(bjlogger::ERROR, test_name + " expected output containing '" + action.expected_output + "' but got '" + output + "'");
        failed_ = true;
        break;
      }

      if (!action.expected_state.empty() && harness_->currentStateName() != action.expected_state) {
        logger.LOG(bjlogger::ERROR, test_name + " expected state '" + action.expected_state + "' but got '" + harness_->currentStateName() + "'");
        failed_ = true;
        break;
      }

      auto resp_msgs = harness_->drainQueue(response_peer_);
      for (const auto &msg : resp_msgs) {
        if (resp_seq_.empty()) {
          logger.LOG(bjlogger::ERROR, test_name + " extraneous message " + msg->getName() + " received");
          failed_ = true;
          break;
        }
        if (msg->kind() == resp_seq_.front()->kind()) {
          resp_seq_.pop();
        } else {
          logger.LOG(bjlogger::ERROR, test_name + " unexpected message " + msg->getName() + " received");
          failed_ = true;
          break;
        }
      }
    }
    if (!resp_seq_.empty()) {
      failed_ = true;
    }
    return !failed_;
  }

private:
  struct Action {
    enum Kind { SendMessage,
                SubmitLine } kind;
    std::shared_ptr<Message> msg;
    std::string line;
    std::string expected_output;
    std::string expected_state;
  };

  std::string response_peer_;
  std::shared_ptr<TestHarness> harness_;
  std::queue<Action> action_seq_;
  std::queue<std::shared_ptr<Message>> resp_seq_;
  bool failed_ = false;
};
