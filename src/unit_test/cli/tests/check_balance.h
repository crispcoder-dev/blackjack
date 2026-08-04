#pragma once

#include "cli/message/messages/to_player/check_balance.h"
#include "unit_test/cli/scripted_test.h"

class CheckBalanceTest : public ScriptedCLITest {
public:
  CheckBalanceTest() {
    addLine("check balance");
    addResponseMessage(std::make_shared<CheckBalanceMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CheckBalanceTest";
  }
};
