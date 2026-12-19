#pragma once

#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIMenuLetterTest : public CLIStepTest {
public:
  CLIMenuLetterTest() {
    line("p")
        .expect("Player", pi_msg::Play)
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("w 100")
        .expect("Player", pi_msg::ChangeWager, "100")
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("b")
        .expect("Player", pi_msg::CheckBalance)
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("c")
        .output("Enter an amount between 25 and 10000 to cash in:")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIMenuLetterTest";
  }
};

class CLIMenuLetterQuitTest : public CLIStepTest {
public:
  CLIMenuLetterQuitTest() {
    // Quit by letter, the state stays Wait until Player sends quit back
    line("q")
        .expect("Player", engine_msg::Quit)
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIMenuLetterQuitTest";
  }
};
