#pragma once

#include "unit_test/cli/scripted_test.h"

class HelpTest : public ScriptedCLITest {
public:
  HelpTest() {
    addLine("help", "Type \"play\" to begin a round of blackjack.");
  }

  std::string getName() const override {
    return "HelpTest";
  }
};
