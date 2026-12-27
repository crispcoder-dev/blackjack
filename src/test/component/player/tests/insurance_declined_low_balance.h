#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

// Declining insurance must work when the balance could not cover the bet.
class PlayerInsuranceDeclinedLowBalanceTest : public InsuranceTestSetup {
public:
  PlayerInsuranceDeclinedLowBalanceTest() {
    startRound("1000");
    send(std::make_shared<InsuranceMessage>("Player", "Rejected"))
        .expect("Game", gp_msg::InsuranceResponse, "Rejected");
  }

  std::string getName() const override {
    return "PlayerInsuranceDeclinedLowBalanceTest";
  }
};
