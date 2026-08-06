#pragma once

#include "bjlogger.h"
#include "unit_test/harness.h"
#include <map>
#include <memory>
#include <queue>
#include <string>

class ActionRunner {
public:
  ActionRunner(const std::string &default_peer, const std::shared_ptr<TestHarness> &harness)
      : default_peer_(default_peer), harness_(harness) {}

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
    addResponseMessage(default_peer_, resp_msg);
  }

  void addResponseMessage(const std::string &peer, const std::shared_ptr<Message> &resp_msg) {
    resp_seqs_[peer].push(resp_msg);
  }

  bool run(const std::string &test_name) {
    while (!action_seq_.empty() && !failed_) {
      Action action = action_seq_.front();
      action_seq_.pop();

      std::string output =
          (action.kind == Action::SendMessage)
              ? harness_->send(action.msg)
              : harness_->submitLine(action.line);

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

      for (auto &entry : resp_seqs_) {
        const std::string &peer = entry.first;
        auto &expected = entry.second;
        auto resp_msgs = harness_->drainQueue(peer);
        for (const auto &msg : resp_msgs) {
          if (expected.empty()) {
            logger.LOG(bjlogger::ERROR, test_name + " extraneous message " + msg->getName() + " received on " + peer);
            failed_ = true;
            break;
          }
          if (msg->kind() == expected.front()->kind()) {
            expected.pop();
          } else {
            logger.LOG(bjlogger::ERROR, test_name + " unexpected message " + msg->getName() + " received on " + peer);
            failed_ = true;
            break;
          }
        }
        if (failed_)
          break;
      }
    }
    for (auto &entry : resp_seqs_) {
      if (!entry.second.empty()) {
        failed_ = true;
      }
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

  std::string default_peer_;
  std::shared_ptr<TestHarness> harness_;
  std::queue<Action> action_seq_;
  std::map<std::string, std::queue<std::shared_ptr<Message>>> resp_seqs_;
  bool failed_ = false;
};
