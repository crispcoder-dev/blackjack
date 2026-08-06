#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceRejectedTest : public InsuranceTestSetup {
public:
  PlayerInsuranceRejectedTest() {
    startRound();
    addMessage(std::make_shared<InsuranceMessage>("Player", "Rejected"));
    addResponseMessage("Game", std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
  }

  std::string getName() const override {
    return "PlayerInsuranceRejectedTest";
  }
};
