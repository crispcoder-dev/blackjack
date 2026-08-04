#pragma once

#include "cli/testable_cli.h"
#include "engine/message/queue.h"
#include "unit_test/test_harness.h"
#include <memory>
#include <string>

class CLITestHarness : public TestHarness {
public:
  void setupCLI() {
    setupSender({ "Player" });
    auto interface_queue = std::make_shared<MessageQueue>("Interface");
    cli_ = std::make_shared<TestableCLI>(sender_, interface_queue);
    attachTarget(cli_, interface_queue);

    // CLI doesn't start unless it receives a restart message.
    send(std::make_shared<RestartMessage>("Interface", ""));
  }

  std::string submitLine(const std::string &line) override {
    return captureStdout([&] { cli_->submitLine(line); });
  }

  std::vector<std::shared_ptr<Message>> drainPlayerQueue() {
    return drainQueue("Player");
  }

  std::string currentStateName() const override {
    return cli_->stateMachine()->getCurrentState()->kind().name();
  }

private:
  std::shared_ptr<TestableCLI> cli_;
};
