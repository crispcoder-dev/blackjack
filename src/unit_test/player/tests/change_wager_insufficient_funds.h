#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "engine/message/kinds.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerChangeWagerInsufficientFundsTest : public PlayerStepTest {
public:
  PlayerChangeWagerInsufficientFundsTest() {
    // Starting balance is 1000
    send(std::make_shared<ChangeWagerMessage>("Player", "1001"))
        .expect("Interface", pi_msg::InsufficientFunds, "Not enough cash")
        .expect("Interface", pi_msg::ChangeWagerResponse, "Rejected")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
  }

  std::string getName() const override {
    return "PlayerChangeWagerInsufficientFundsTest";
  }
};
