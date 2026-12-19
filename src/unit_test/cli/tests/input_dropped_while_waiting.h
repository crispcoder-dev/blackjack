#pragma once

#include "cli/state/kinds.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIInputDroppedWhileWaitingTest : public CLIStepTest {
public:
  CLIInputDroppedWhileWaitingTest() {
    line("1")
        .expect("Player", pi_msg::Play)
        .state(cli_state::Wait.name());

    // Lines typed while waiting for Player are dropped, not queued
    line("1")
        .state(cli_state::Wait.name());

    line("p")
        .state(cli_state::Wait.name());

    line("3 100")
        .state(cli_state::Wait.name());

    line("hit")
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .output("Main Menu:")
        .state(cli_state::Wait.name());

    line("4")
        .expect("Player", pi_msg::CheckBalance)
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIInputDroppedWhileWaitingTest";
  }
};
