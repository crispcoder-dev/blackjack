#pragma once

#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceResultNotAcceptedTest : public InsuranceTestSetup {
public:
  PlayerInsuranceResultNotAcceptedTest() {
    startRound();

    // The result must be ignored because insurance was never accepted,
    // so the balance stays at 1000 - 25.
    send(std::make_shared<InsuranceResultMessage>("Player", "Win"));

    send(std::make_shared<LoseMessage>("Player", "1|1|0"))
        .expect("Interface", pi_msg::DisplayHandOutcome, "Lose|0|975");
  }

  std::string getName() const override {
    return "PlayerInsuranceResultNotAcceptedTest";
  }
};
