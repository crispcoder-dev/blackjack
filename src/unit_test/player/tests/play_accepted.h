#pragma once

#include "cli/message/messages/to_player/play.h"
#include "engine/message/kinds.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerPlayAcceptedTest : public PlayerStepTest {
public:
  PlayerPlayAcceptedTest() {
    // Play message as sent by the interface.
    // The player asks the game for the wager and tells the interface to switch phase.
    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, "25")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());
  }

  std::string getName() const override {
    return "PlayerPlayAcceptedTest";
  }
};
