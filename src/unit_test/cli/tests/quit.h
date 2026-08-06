#pragma once

#include "engine/message/messages/quit.h"
#include "engine/state/kinds.h"
#include "unit_test/cli/scripted.h"

class CLIQuitTest : public ScriptedCLITest {
public:
  CLIQuitTest() {
    // User types play
    addLine("quit", "", cli_state::Wait.name());
    // CLI sends quit to player
    addResponseMessage(std::make_shared<QuitMessage>("Player", ""));
    // Player sends quit back to CLI
    addMessage(std::make_shared<QuitMessage>("Interface", ""), "", engine_state::Quit.name());
  }

  std::string getName() const override {
    return "CLIQuitTest";
  }
};
