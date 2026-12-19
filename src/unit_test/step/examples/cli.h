#pragma once

#include "cli/state/kinds.h"
#include "engine/message/kinds.h"
#include "engine/message/messages/quit.h"
#include "engine/state/kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

// Same flow as CLICashInTest, with the prompt and the amount checked.
class CLICashInStepExample : public CLIStepTest {
public:
  CLICashInStepExample() {
    line("cash in")
        .output("Enter an amount between 25 and 10000 to cash in:");

    line("100")
        .expect("Player", pi_msg::CashIn, "100");
  }

  std::string getName() const override {
    return "CLICashInStepExample";
  }
};

// Same flow as CLIQuitTest: a typed line, a message and a state check on each.
class CLIQuitStepExample : public CLIStepTest {
public:
  CLIQuitStepExample() {
    line("quit")
        .expect("Player", engine_msg::Quit)
        .state(cli_state::Wait.name());

    send(std::make_shared<QuitMessage>("Interface", ""))
        .state(engine_state::Quit.name());
  }

  std::string getName() const override {
    return "CLIQuitStepExample";
  }
};
