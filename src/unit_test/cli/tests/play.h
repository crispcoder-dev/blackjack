#pragma once

#include "cli/message/messages/to_player/play.h"
#include "unit_test/cli/scripted_test.h"

class PlayTest : public ScriptedCLITest {
public:
  PlayTest() {
    addLine("play");
    addResponseMessage(std::make_shared<PlayMessage>("Player", ""));
  }

  std::string getName() const override {
    return "PlayTest";
  }
};
