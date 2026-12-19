#pragma once

#include "engine/message/message.h"
#include "unit_test/step/harness.h"
#include "unit_test/step/runner.h"
#include "unit_test/test.h"
#include <memory>
#include <string>

/**
 * Base class for a test written as a script of steps.
 *
 *   send(std::make_shared<PlayMessage>("Player", ""))
 *       .expect("Game", gp_msg::Wager, "25")
 *       .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());
 *
 * See StepRunner for how a step is checked.
 */
class StepTest : public Test {
public:
  bool run() override {
    std::shared_ptr<StepHarness> harness = makeHarness();
    return runner_.run(getName(), *harness);
  }

protected:
  /**
   * Builds a fresh subsystem under test. Called once per run.
   */
  virtual std::shared_ptr<StepHarness> makeHarness() = 0;

  StepRunner::StepRef send(const std::shared_ptr<Message> &msg) {
    return runner_.addSend(msg);
  }

  StepRunner::StepRef line(const std::string &text) {
    return runner_.addLine(text);
  }

private:
  StepRunner runner_;
};
