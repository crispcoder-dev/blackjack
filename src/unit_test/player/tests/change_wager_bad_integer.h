#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "engine/message/kinds.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerChangeWagerBadIntegerTest : public PlayerStepTest {
public:
  PlayerChangeWagerBadIntegerTest() {
    send(std::make_shared<ChangeWagerMessage>("Player", "abc"))
        .expect("Interface", pi_msg::ChangeWagerResponse, "Rejected")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
  }

  std::string getName() const override {
    return "PlayerChangeWagerBadIntegerTest";
  }
};
