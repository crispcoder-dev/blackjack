#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceAcceptedTest : public InsuranceTestSetup {
public:
  PlayerInsuranceAcceptedTest() {
    startRound();
    addMessage(std::make_shared<InsuranceMessage>("Player", "Accepted"));
    addResponseMessage("Game", std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
  }

  std::string getName() const override {
    return "PlayerInsuranceAcceptedTest";
  }
};
