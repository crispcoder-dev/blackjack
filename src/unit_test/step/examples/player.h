#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "cli/message/messages/to_player/play.h"
#include "engine/message/kinds.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/wager_response.h"
#include "game/message/messages/to_player/win.h"
#include "interface/gp_msg.h"
#include "interface/phase_kinds.h"
#include "interface/pi_msg.h"
#include "unit_test/step/player.h"
#include <memory>
#include <string>

// Same flow as PlayerWinTest, with the bodies checked. The player starts
// with 1000, bets 25 and is paid 50, so the balance ends at 1025.
class PlayerWinStepExample : public PlayerStepTest {
public:
  PlayerWinStepExample() {
    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, "25")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WagerResponseMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::PlayResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WinMessage>("Player", "1|1|50"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Win|50|1025");
  }

  std::string getName() const override {
    return "PlayerWinStepExample";
  }
};

// Insurance on an odd wager: the stake is 12 and a win pays 24. The hand
// itself is lost with no payout, so the balance ends at 1000 - 25 + 24.
class PlayerInsuranceWinOddWagerStepExample : public PlayerStepTest {
public:
  PlayerInsuranceWinOddWagerStepExample() {
    send(std::make_shared<PlayMessage>("Player", ""))
        .expect("Game", gp_msg::Wager, "25")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<WagerResponseMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::PlayResponse, "Accepted")
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Play.name());

    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");

    send(std::make_shared<InsuranceResultMessage>("Player", "Win"))
        .expect("Interface", pi_msg::DisplayInsuranceResult, "Win");

    send(std::make_shared<LoseMessage>("Player", "1|1|0"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Lose|0|999");
  }

  std::string getName() const override {
    return "PlayerInsuranceWinOddWagerStepExample";
  }
};
