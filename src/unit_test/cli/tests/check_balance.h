#pragma once

#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <string>

class CLICheckBalanceTest : public CLIStepTest {
public:
  CLICheckBalanceTest() {
    line("check balance")
        .expect("Player", pi_msg::CheckBalance);
  }

  std::string getName() const override {
    return "CLICheckBalanceTest";
  }
};
