#pragma once

#include "cli/message/messages/to_player/check_balance.h"
#include "unit_test/cli/scripted.h"

class CLICheckBalanceTest : public ScriptedCLITest {
public:
  CLICheckBalanceTest() {
    addLine("check balance");
    addResponseMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CLICheckBalanceTest";
  }
};
