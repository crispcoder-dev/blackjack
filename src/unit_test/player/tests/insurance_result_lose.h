#pragma once

#include "game/message/messages/to_player/insurance_result.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceResultLoseTest : public InsuranceTestSetup {
public:
  PlayerInsuranceResultLoseTest() {
    startRound();
    addMessage(std::make_shared<InsuranceResultMessage>("Player", "Lose"));
    addResponseMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Lose"));
  }

  std::string getName() const override {
    return "PlayerInsuranceResultLoseTest";
  }
};
