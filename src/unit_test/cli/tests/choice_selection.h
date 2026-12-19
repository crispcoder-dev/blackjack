#pragma once

#include "cli/state/kinds.h"
#include "interface/pi_msg.h"
#include "player/message/messages/to_interface/request_choice.h"
#include "unit_test/step/cli.h"
#include <memory>
#include <string>

class CLIChoiceSelectionTest : public CLIStepTest {
public:
  CLIChoiceSelectionTest() {
    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nSplit\nSurrender\nDouble Down\n"))
        .output("Select:")
        .output("  1. (h)it")
        .output("  2. (s)tand")
        .output("  3. s(p)lit")
        .output("  4. su(r)render")
        .output("  5. (d)ouble down")
        .state(cli_state::Wait.name());

    line("1")
        .expect("Player", pi_msg::Choice, "Hit")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nSplit\nSurrender\nDouble Down\n"))
        .state(cli_state::Wait.name());

    line("s")
        .expect("Player", pi_msg::Choice, "Stand")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nSplit\nSurrender\nDouble Down\n"))
        .state(cli_state::Wait.name());

    line("split")
        .expect("Player", pi_msg::Choice, "Split")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nSplit\nSurrender\nDouble Down\n"))
        .state(cli_state::Wait.name());

    line("r")
        .expect("Player", pi_msg::Choice, "Surrender")
        .state(cli_state::Wait.name());

    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nSplit\nSurrender\nDouble Down\n"))
        .state(cli_state::Wait.name());

    line("5")
        .expect("Player", pi_msg::Choice, "DoubleDown")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChoiceSelectionTest";
  }
};

class CLIChoicePartialPromptTest : public CLIStepTest {
public:
  CLIChoicePartialPromptTest() {
    send(std::make_shared<RequestChoiceMessage>("Interface", "Hit\nStand\nDouble Down\n"))
        .output("Select:")
        .output("  1. (h)it")
        .output("  2. (s)tand")
        .output("  5. (d)ouble down")
        .state(cli_state::Wait.name());

    line("d")
        .expect("Player", pi_msg::Choice, "DoubleDown")
        .state(cli_state::Wait.name());
  }

  std::string getName() const override {
    return "CLIChoicePartialPromptTest";
  }
};
