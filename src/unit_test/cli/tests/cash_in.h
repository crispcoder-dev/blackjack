#pragma once

#include "cli/message/messages/to_player/cash_in.h"
#include "unit_test/cli/scripted.h"

class CLICashInTest : public ScriptedCLITest {
public:
  CLICashInTest() {
    addLine("cash in");
    addLine("100");
    addResponseMessage(std::make_shared<CashInMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CLICashInTest";
  }
};
