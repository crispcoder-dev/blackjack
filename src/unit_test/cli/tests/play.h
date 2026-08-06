#pragma once

#include "cli/message/messages/to_player/play.h"
#include "unit_test/cli/scripted.h"

class CLIPlayTest : public ScriptedCLITest {
public:
  CLIPlayTest() {
    addLine("play");
    addResponseMessage(std::make_shared<PlayMessage>("Player", ""));
  }

  std::string getName() const override {
    return "CLIPlayTest";
  }
};
