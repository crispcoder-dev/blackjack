#pragma once

#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/messages/quit.h"
#include "engine/state/kinds.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIQuitTest : public CLIStepTest {
public:
  CLIQuitTest() {
    // User types quit, CLI sends quit to player
    line("quit")
        .expect("Player", engine_msg::Quit)
        .state(cli_state::Wait.name());

    // Player sends quit back to CLI
    send(std::make_shared<QuitMessage>("Interface", ""))
        .state(engine_state::Quit.name());
  }

  std::string getName() const override {
    return "CLIQuitTest";
  }
};
