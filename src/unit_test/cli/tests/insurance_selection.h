#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "player/message/messages/to_interface/request_insurance.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIInsuranceSelectionTest : public CLIStepTest {
public:
  CLIInsuranceSelectionTest() {
    send(std::make_shared<RequestInsuranceMessage>("Interface", ""))
        .output("Insurance?  1. (y)es  2. (n)o")
        .state(cli_state::Wait.name());

    line("maybe")
        .output("Invalid option")
        .state(cli_state::Wait.name());

    line("1")
        .expect("Player", pi_msg::Insurance, "Accepted")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestInsuranceMessage>("Interface", ""))
        .state(cli_state::Wait.name());

    line("n")
        .expect("Player", pi_msg::Insurance, "Rejected")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestInsuranceMessage>("Interface", ""))
        .state(cli_state::Wait.name());

    line("yes")
        .expect("Player", pi_msg::Insurance, "Accepted")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIInsuranceSelectionTest";
  }
};
