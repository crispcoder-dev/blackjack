#pragma once

#include "unit_test/cli/scripted.h"

class CLIHelpTest : public ScriptedCLITest {
public:
  CLIHelpTest() {
    addLine("help", "Type \"play\" to begin a round of blackjack.");
  }

  std::string getName() const override {
    return "CLIHelpTest";
  }
};
