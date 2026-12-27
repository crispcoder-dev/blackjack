#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceInsufficientFundsTest : public InsuranceTestSetup {
public:
  PlayerInsuranceInsufficientFundsTest() {
    startRound("1000");
    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Interface", pi_msg::InsufficientFunds, "Not enough cash for insurance.")
        .expect("Game", gp_msg::InsuranceResponse, "Rejected");
  }

  std::string getName() const override {
    return "PlayerInsuranceInsufficientFundsTest";
  }
};
