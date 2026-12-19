#pragma once

#include "cli/message/messages/to_player/play.h"
#include "engine/message/kinds.h"
#include "game/message/messages/to_player/surrender.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerSurrenderOutcomeTest : public PlayerStepTest {
public:
  PlayerSurrenderOutcomeTest() {
    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, "25")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WagerResponseMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::PlayResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<GameSurrenderMessage>("Player", "1|1|12"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Surrender|12|987");
  }

  std::string getName() const override {
    return "PlayerSurrenderOutcomeTest";
  }
};
