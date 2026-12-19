#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <string>

class CLIChangeWagerTest : public CLIStepTest {
public:
  CLIChangeWagerTest() {
    line("change wager")
        .output("Enter an amount between 25 and 3000 to wager:")
        .state(cli_state::Wait.name());

    line("100")
        .expect("Player", pi_msg::ChangeWager, "100");
  }

  std::string getName() const override {
    return "CLIChangeWagerTest";
  }
};
