#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <string>

class CLICashInTest : public CLIStepTest {
public:
  CLICashInTest() {
    line("cash in")
        .output("Enter an amount between 25 and 10000 to cash in:")
        .state(cli_state::Wait.name());

    line("100")
        .expect("Player", pi_msg::CashIn, "100");
  }

  std::string getName() const override {
    return "CLICashInTest";
  }
};
