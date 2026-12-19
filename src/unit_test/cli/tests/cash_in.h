#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLICashInTest : public CLIStepTest {
public:
  CLICashInTest() {
    line("cash in 100")
        .expect("Player", pi_msg::CashIn, "100")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLICashInTest";
  }
};
