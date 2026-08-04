#pragma once

#include "unit_test/cli/test.h"
#include "unit_test/cli/test_harness.h"
#include "unit_test/scripted_test.h"
#include <memory>

class ScriptedCLITest : public ScriptedTest {
public:
  ScriptedCLITest() : ScriptedTest("Player", makeHarness()) {}

protected:
  std::string currentStateName() const {
    return std::static_pointer_cast<CLITestHarness>(harness_)->currentStateName();
  }

private:
  static std::shared_ptr<TestHarness> makeHarness() {
    auto h = std::make_shared<CLITestHarness>();
    h->setupCLI();
    return h;
  }
};
