#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "player/message/messages/to_interface/request_choice.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChoiceNotOfferedTest : public CLIStepTest {
public:
  CLIChoiceNotOfferedTest() {
    // Options that were not offered are rejected and the prompt stays
    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\n"))
        .output("Select:")
        .output("  1. (h)it")
        .output("  2. (s)tand")
        .state(cli_state::Wait.name());

    line("3")
        .output("Invalid option")
        .output("Select:")
        .state(cli_state::Wait.name());

    line("p")
        .output("Invalid option")
        .output("Select:")
        .state(cli_state::Wait.name());

    line("split")
        .output("Invalid option")
        .output("Select:")
        .state(cli_state::Wait.name());

    line("x")
        .output("Invalid option")
        .output("Select:")
        .state(cli_state::Wait.name());

    line("2")
        .expect("Player", pi_msg::Choice, "Stand")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChoiceNotOfferedTest";
  }
};
