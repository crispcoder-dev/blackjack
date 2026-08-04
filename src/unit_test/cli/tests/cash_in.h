#pragma once

#include "cli/message/messages/to_player/cash_in.h"
#include "unit_test/cli/scripted_test.h"

class CashInTest : public ScriptedCLITest {
public:
  CashInTest() {
    addLine("cash in");
    addLine("100");
    addResponseMessage(std::make_shared<CashInMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CashInTest";
  }
};
