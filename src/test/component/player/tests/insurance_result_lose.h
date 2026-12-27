#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceResultLoseTest : public InsuranceTestSetup {
public:
  PlayerInsuranceResultLoseTest() {
    startRound();
    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");

    send(std::make_shared<InsuranceResultMessage>("Player", "Lose"))
        .expect("Interface", pi_msg::DisplayInsuranceResult, "Lose");
  }

  std::string getName() const override {
    return "PlayerInsuranceResultLoseTest";
  }
};
