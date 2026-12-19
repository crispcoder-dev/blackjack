#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChangeWagerBadAmountTest : public CLIStepTest {
public:
  CLIChangeWagerBadAmountTest() {
    line("change wager abc")
        .output("Amount must be a whole number between 25 and 3000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("change wager 100 200")
        .output("Amount must be a whole number between 25 and 3000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("change wager 100")
        .expect("Player", pi_msg::ChangeWager, "100")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChangeWagerBadAmountTest";
  }
};
