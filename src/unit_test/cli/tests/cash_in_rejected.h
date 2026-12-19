#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLICashInRejectedTest : public CLIStepTest {
public:
  CLICashInRejectedTest() {
    // Rejected lines leave the menu active, so the last line is handled as a command
    line("cash in")
        .output("Usage: cash in <amount>, between 25 and 10000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("cash in abc")
        .output("Amount must be a whole number between 25 and 10000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("cash in 24")
        .output("Invalid amount. Min is 25. Max is 10000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("cash in 10001")
        .output("Invalid amount. Min is 25. Max is 10000.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("cash in 25")
        .expect("Player", pi_msg::CashIn, "25")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLICashInRejectedTest";
  }
};

class CLICashInUpperBoundTest : public CLIStepTest {
public:
  CLICashInUpperBoundTest() {
    line("cash in 10000")
        .expect("Player", pi_msg::CashIn, "10000")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLICashInUpperBoundTest";
  }
};
