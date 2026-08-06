#pragma once

#include "cli/state/kinds.h"
#include "engine/message/messages/set_interface_phase.h"
#include "interface/phase_kinds.h"
#include "unit_test/cli/scripted.h"

class CLISetInterfacePhaseTest : public ScriptedCLITest {
public:
  CLISetInterfacePhaseTest() {
    addMessage(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Play.name()),
               "",
               cli_state::Play.name());
    addMessage(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Wait.name()),
               "",
               cli_state::Wait.name());
    addMessage(std::make_shared<SetInterfacePhaseMessage>("Interface", bj_phase::Menu.name()),
               "",
               cli_state::Wait.name()); // Wait is expected
  }

  std::string getName() const override {
    return "CLISetInterfacePhaseTest";
  }
};
