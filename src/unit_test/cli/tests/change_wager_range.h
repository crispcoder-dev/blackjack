#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChangeWagerBelowRangeTest : public CLIStepTest {
public:
  CLIChangeWagerBelowRangeTest() {
    line("change wager 24")
        .output("Invalid amount. Min is 25. Max is 3000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("change wager 25")
        .expect("Player", pi_msg::ChangeWager, "25")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChangeWagerBelowRangeTest";
  }
};

class CLIChangeWagerAboveRangeTest : public CLIStepTest {
public:
  CLIChangeWagerAboveRangeTest() {
    line("change wager 3001")
        .output("Invalid amount. Min is 25. Max is 3000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("change wager 3000")
        .expect("Player", pi_msg::ChangeWager, "3000")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChangeWagerAboveRangeTest";
  }
};
