#pragma once

#include "unit_test/step/cli.h"
#include <string>

class CLIHelpTest : public CLIStepTest {
public:
  CLIHelpTest() {
    line("help")
        .output("Type \"play\" to begin a round of blackjack.");
  }

  std::string getName() const override {
    return "CLIHelpTest";
  }
};
