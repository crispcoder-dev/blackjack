#pragma once

#include "unit_test/action_runner.h"
#include "unit_test/harness.h"
#include "unit_test/test.h"
#include <memory>
#include <string>

class ScriptedTest : public Test {
public:
  ScriptedTest(const std::string &response_peer, const std::shared_ptr<TestHarness> &harness)
      : harness_(harness), runner_(response_peer, harness) {}

  bool run() override {
    return runner_.run(getName());
  }

protected:
  void addMessage(const std::shared_ptr<Message> &msg,
                  const std::string &expected_output = "",
                  const std::string &expected_state = "") {
    runner_.addMessage(msg, expected_output, expected_state);
  }

  void addLine(const std::string &line,
               const std::string &expected_output = "",
               const std::string &expected_state = "") {
    runner_.addLine(line, expected_output, expected_state);
  }

  void addResponseMessage(const std::shared_ptr<Message> &resp_msg) {
    runner_.addResponseMessage(resp_msg);
  }

  void addResponseMessage(const std::string &peer, const std::shared_ptr<Message> &resp_msg) {
    runner_.addResponseMessage(peer, resp_msg);
  }

  std::shared_ptr<TestHarness> harness_;

private:
  ActionRunner runner_;
};
