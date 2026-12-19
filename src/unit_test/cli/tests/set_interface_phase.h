#pragma once

#include "cli/state/kinds.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLISetInterfacePhaseTest : public CLIStepTest {
public:
  CLISetInterfacePhaseTest() {
    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Play.name()))
        .state(cli_state::Play.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Wait.name()))
        .state(cli_state::Wait.name());

    send(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()))
        .state(cli_state::Wait.name()); // Wait is expected
  }

  std::string getName() const override {
    return "CLISetInterfacePhaseTest";
  }
};
