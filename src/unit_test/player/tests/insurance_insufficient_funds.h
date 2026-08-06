#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceInsufficientFundsTest : public InsuranceTestSetup {
public:
  PlayerInsuranceInsufficientFundsTest() {
    startRound("1000");
    addMessage(std::make_shared<InsuranceMessage>("Player", "Accepted"));
    addResponseMessage(
        "Interface",
        std::make_shared<InsufficientFundsMessage>("Interface", "Insufficient funds to place insurance bet."));
    addResponseMessage("Game", std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
  }

  std::string getName() const override {
    return "PlayerInsuranceInsufficientFundsTest";
  }
};
