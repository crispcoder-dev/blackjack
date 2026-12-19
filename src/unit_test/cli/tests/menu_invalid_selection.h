#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIMenuInvalidSelectionTest : public CLIStepTest {
public:
  CLIMenuInvalidSelectionTest() {
    // Invalid lines leave the menu active, so the last line is a valid command
    line("0")
        .output("Invalid option.")
        .output("Main Menu:")
        .output("  2. (c)ash in <amount>")
        .output("  3. change (w)ager <amount>")
        .state(cli_state::Wait.name());

    line("7")
        .output("Invalid option.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("x")
        .output("Invalid option.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("1 5")
        .output("Invalid option.")
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("play")
        .expect("Player", pi_msg::Play)
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIMenuInvalidSelectionTest";
  }
};
