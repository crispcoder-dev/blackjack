#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "engine/message/kinds.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/round_completed.h"
#include "interface/phase_kinds.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceStaleBetTest : public InsuranceTestSetup {
public:
  PlayerInsuranceStaleBetTest() {
    // Round 1: insurance is accepted but its result never arrives
    startRound();

    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");

    send(std::make_shared<LoseMessage>("Player", "1|1|0"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Lose|0|975");

    send(std::make_shared<GameRoundCompletedMessage>("Player", ""))
        .expect("Interface", pi_msg::RoundCompleted)
        .expect("Interface", engine_msg::SetInterfacePhase, bj_phase::Menu.name());

    // Round 2
    startRound();

    // The bet accepted in round 1 must not carry into round 2, so this
    // result is ignored.
    send(std::make_shared<InsuranceResultMessage>("Player", "Win"));

    send(std::make_shared<LoseMessage>("Player", "1|1|0"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Lose|0|950");
  }

  std::string getName() const override {
    return "PlayerInsuranceStaleBetTest";
  }
};
