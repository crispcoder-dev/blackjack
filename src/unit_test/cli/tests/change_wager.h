#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChangeWagerTest : public CLIStepTest {
public:
  CLIChangeWagerTest() {
    line("change wager 100")
        .expect("Player", pi_msg::ChangeWager, "100")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChangeWagerTest";
  }
};
