#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChangeWagerMissingAmountTest : public CLIStepTest {
public:
  CLIChangeWagerMissingAmountTest() {
    // Rejected line leaves the menu active, so the next command is handled
    line("change wager")
        .output("Usage: change wager <amount>, between 25 and 3000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("check balance")
        .expect("Player", pi_msg::CheckBalance)
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChangeWagerMissingAmountTest";
  }
};
