#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceResultWinTest : public InsuranceTestSetup {
public:
  PlayerInsuranceResultWinTest() {
    startRound();
    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");

    send(std::make_shared<InsuranceResultMessage>("Player", "Win"))
        .expect("Interface", pi_msg::DisplayInsuranceResult, "Win");
  }

  std::string getName() const override {
    return "PlayerInsuranceResultWinTest";
  }
};
