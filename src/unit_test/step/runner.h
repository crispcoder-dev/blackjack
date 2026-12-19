#pragma once

#include "bjlogger.h"
#include "engine/message/kind.h"
#include "engine/message/message.h"
#include "unit_test/step/harness.h"
#include "unit_test/step/matcher.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

/**
 * A test script made of steps. A step is one input to the subsystem under
 * test, either a message or a line of console input, together with everything
 * that input must produce.
 *
 * After each step the messages the subsystem sent are compared with the
 * expected ones: same number, same order, same recipient, same kind and a
 * matching body. A step with no expected messages expects none to be sent.
 * The first step that does not match fails the test and a report of every
 * difference in that step is printed to stdout and written to the log.
 */
class StepRunner {
public:
  /**
   * Returned by addSend and addLine to attach expectations to the step just added.
   */
  class StepRef {
  public:
    StepRef(StepRunner *runner, size_t index) : runner_(runner), index_(index) {}

    /**
     * Expects the next message sent in this step to go to peer, with this kind and body.
     * With no body given the body must be empty.
     */
    StepRef expect(const std::string &peer, const MessageKind &kind, const BodyMatcher &body = BodyMatcher("")) {
      runner_->steps_[index_].expected.push_back(Expectation(peer, kind, body));
      return *this;
    }

    /**
     * Expects the stdout printed during this step to contain text.
     */
    StepRef output(const std::string &text) {
      runner_->steps_[index_].expected_output.push_back(text);
      return *this;
    }

    /**
     * Expects the subsystem to be in this state once the step is done.
     */
    StepRef state(const std::string &state_name) {
      runner_->steps_[index_].check_state = true;
      runner_->steps_[index_].expected_state = state_name;
      return *this;
    }

  private:
    StepRunner *runner_;
    size_t index_;
  };

  /**
   * Adds a step that sends msg to the subsystem under test.
   */
  StepRef addSend(const std::shared_ptr<Message> &msg) {
    Step step;
    step.input = Step::SendMessage;
    step.msg = msg;
    steps_.push_back(step);
    return StepRef(this, steps_.size() - 1);
  }

  /**
   * Adds a step that feeds a line of console input to the subsystem under test.
   */
  StepRef addLine(const std::string &line) {
    Step step;
    step.input = Step::SubmitLine;
    step.line = line;
    steps_.push_back(step);
    return StepRef(this, steps_.size() - 1);
  }

  /**
   * Runs every step against the harness. Returns true if all of them matched.
   */
  bool run(const std::string &test_name, StepHarness &harness) const {
    // Anything the subsystem sent while it was being set up is not part of a step.
    harness.takeSent();

    for (size_t i = 0; i < steps_.size(); i++) {
      std::vector<std::string> problems = runStep(steps_[i], harness);
      if (!problems.empty()) {
        report(test_name, i, problems);
        return false;
      }
    }
    return true;
  }

private:
  struct Expectation {
    Expectation(const std::string &peer, const MessageKind &kind, const BodyMatcher &body)
        : peer(peer), kind(kind), body(body) {}

    std::string peer;
    MessageKind kind;
    BodyMatcher body;
  };

  struct Step {
    enum Input { SendMessage,
                 SubmitLine };

    Input input = SendMessage;
    std::shared_ptr<Message> msg;
    std::string line;
    std::vector<Expectation> expected;
    std::vector<std::string> expected_output;
    bool check_state = false;
    std::string expected_state;
  };

  /**
   * Runs one step and returns a description of each thing that did not match.
   */
  static std::vector<std::string> runStep(const Step &step, StepHarness &harness) {
    std::vector<std::string> problems;

    std::string output;
    if (step.input == Step::SendMessage) {
      if (step.msg->getRecipient() != harness.targetName()) {
        problems.push_back("the message is addressed to '" + step.msg->getRecipient() +
                           "' but the subsystem under test is '" + harness.targetName() + "'");
        return problems;
      }
      output = harness.send(step.msg);
    } else {
      if (!harness.acceptsLines()) {
        problems.push_back("the subsystem under test does not take console input");
        return problems;
      }
      output = harness.submitLine(step.line);
    }

    compareMessages(step.expected, harness.takeSent(), problems);

    for (const auto &text : step.expected_output) {
      if (output.find(text) == std::string::npos) {
        problems.push_back("output does not match\n      expected  to contain " + BodyMatcher::quote(text) +
                           "\n      received  " + BodyMatcher::quote(output));
      }
    }

    if (step.check_state && harness.currentStateName() != step.expected_state) {
      problems.push_back("state differs\n      expected  '" + step.expected_state +
                         "'\n      received  '" + harness.currentStateName() + "'");
    }

    return problems;
  }

  static void compareMessages(const std::vector<Expectation> &expected,
                              const std::vector<std::shared_ptr<Message>> &received,
                              std::vector<std::string> &problems) {
    size_t count = expected.size() > received.size() ? expected.size() : received.size();
    for (size_t i = 0; i < count; i++) {
      std::string position = "message " + std::to_string(i + 1) + ": ";

      if (i >= received.size()) {
        problems.push_back(position + "not received\n      expected  " + describe(expected[i]));
        continue;
      }
      if (i >= expected.size()) {
        problems.push_back(position + "not expected\n      received  " + describe(received[i]));
        continue;
      }

      std::string differs;
      if (received[i]->getRecipient() != expected[i].peer) {
        differs = "recipient";
      }
      if (received[i]->kind() != expected[i].kind) {
        differs += differs.empty() ? "kind" : ", kind";
      }
      if (!expected[i].body.matches(received[i]->getBody())) {
        differs += differs.empty() ? "body" : ", body";
      }
      if (!differs.empty()) {
        problems.push_back(position + "differs in " + differs + "\n      expected  " + describe(expected[i]) +
                           "\n      received  " + describe(received[i]));
      }
    }
  }

  static std::string describe(const Expectation &expectation) {
    return "to " + expectation.peer + "  " + expectation.kind.name() + "  " + expectation.body.describe();
  }

  static std::string describe(const std::shared_ptr<Message> &msg) {
    return "to " + msg->getRecipient() + "  " + msg->kind().name() + "  " + BodyMatcher::quote(msg->getBody());
  }

  static std::string describe(const Step &step) {
    if (step.input == Step::SendMessage) {
      return std::string("send ") + step.msg->kind().name() + " " + BodyMatcher::quote(step.msg->getBody());
    }
    return "line " + BodyMatcher::quote(step.line);
  }

  void report(const std::string &test_name, size_t step_index, const std::vector<std::string> &problems) const {
    std::string text = test_name + ": step " + std::to_string(step_index + 1) + " of " +
                       std::to_string(steps_.size()) + " did not match (" + describe(steps_[step_index]) + ")";
    for (const auto &problem : problems) {
      text += "\n    " + problem;
    }
    std::cout << text << "\n";
    logger.LOG(bjlogger::ERROR, text);
  }

  std::vector<Step> steps_;
};
