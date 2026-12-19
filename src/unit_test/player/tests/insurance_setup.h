#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/kinds.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class InsuranceTestSetup : public PlayerStepTest {
protected:
  void startRound(const std::string &wager = "25") {
    if (wager != "25") {
      send(std::make_shared<ChangeWagerMessage>("Player", wager))
          .expect("Interface", pi_msg::ChangeWagerResponse, "Accepted")
          .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
    }

    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, wager)
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WagerResponseMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::PlayResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());
  }
};
