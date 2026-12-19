#pragma once

#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/kinds.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

class PlayerPlayInsufficientFundsTest : public PlayerStepTest {
public:
  PlayerPlayInsufficientFundsTest() {
    send(std::make_shared<ChangeWagerMessage>("Player", "1000"))
        .expect("Interface", pi_msg::ChangeWagerResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());

    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, "1000")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WagerResponseMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::PlayResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<GameRoundCompletedMessage>("Player", ""))
        .expect("Interface", pi_msg::RoundCompleted)
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());

    // Balance is now 0, this should reject.
    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Interface", pi_msg::InsufficientFunds, "Not enough cash")
        .expect("Interface", pi_msg::PlayResponse, "Rejected")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());
  }

  std::string getName() const override {
    return "PlayerPlayInsufficientFundsTest";
  }
};
