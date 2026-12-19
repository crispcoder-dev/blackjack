#pragma once

#include "cli/message/messages/to_player/check_balance.h"
#include "engine/message/kinds.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerCheckBalanceTest : public PlayerStepTest {
public:
  PlayerCheckBalanceTest() {
    send(std::make_shared<CheckBalanceMessage>("Player", ""))
        .expect("Interface", pi_msg::DisplayBalance, "1000")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
  }

  std::string getName() const override {
    return "PlayerCheckBalanceTest";
  }
};
