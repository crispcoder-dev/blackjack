#pragma once

#include "engine/message/messages/restart.h"
#include "engine/message/queue.h"
#include "unit_test/cli/testable_cli.h"
#include "unit_test/step/harness.h"
#include "unit_test/step/test.h"
#include <memory>
#include <string>

class CLIStepHarness : public StepHarness {
public:
  CLIStepHarness() {
    auto interface_queue = std::make_shared<MessageQueue>("Interface");
    cli_ = std::make_shared<TestableCLI>(sender_, interface_queue);
    attach(cli_, interface_queue);

    // CLI doesn't start unless it receives a restart message.
    send(std::make_shared<RestartMessage>("Interface", ""));
  }

  bool acceptsLines() const override {
    return true;
  }

  std::string submitLine(const std::string &line) override {
    return captureStdout([&] { cli_->submitLine(line); });
  }

  std::string currentStateName() const override {
    return cli_->stateMachine()->getCurrentState()->kind().name();
  }

private:
  std::shared_ptr<TestableCLI> cli_;
};

class CLIStepTest : public StepTest {
protected:
  std::shared_ptr<StepHarness> makeHarness() override {
    return std::make_shared<CLIStepHarness>();
  }
};
