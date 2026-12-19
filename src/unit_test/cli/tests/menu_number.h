#pragma once

#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIMenuNumberTest : public CLIStepTest {
public:
  CLIMenuNumberTest() {
    line("1")
        .expect("Player", pi_msg::Play)
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("3 100")
        .expect("Player", pi_msg::ChangeWager, "100")
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("4")
        .expect("Player", pi_msg::CheckBalance)
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("2")
        .output("Enter an amount between 25 and 10000 to cash in:")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIMenuNumberTest";
  }
};

class CLIMenuNumberQuitTest : public CLIStepTest {
public:
  CLIMenuNumberQuitTest() {
    // Quit by number, the state stays Wait until Player sends quit back
    line("5")
        .expect("Player", engine_msg::Quit)
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIMenuNumberQuitTest";
  }
};
