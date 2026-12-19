#pragma once

#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <string>

class CLIPlayTest : public CLIStepTest {
public:
  CLIPlayTest() {
    line("play")
        .expect("Player", pi_msg::Play);
  }

  std::string getName() const override {
    return "CLIPlayTest";
  }
};
