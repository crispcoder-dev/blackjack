#pragma once

#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIHelpTest : public CLIStepTest {
public:
  CLIHelpTest() {
    line("help")
        .output("Type \"play\" to begin a round of blackjack.")
        .output("Type \"change wager <amount>\" to set a new wager amount per hand.")
        .output("Type \"cash in <amount>\" to add money to player balance.");

    line("6")
        .output("Type \"play\" to begin a round of blackjack.");

    line("h")
        .output("Type \"play\" to begin a round of blackjack.");
  }

  std::string getName() const override {
    return "CLIHelpTest";
  }
};
