#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "unit_test/cli/scripted.h"

class CLIChangeWagerTest : public ScriptedCLITest {
public:
  CLIChangeWagerTest() {
    addLine("change wager");
    addLine("100");
    addResponseMessage(std::make_shared<ChangeWagerMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CLIChangeWagerTest";
  }
};
