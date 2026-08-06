#pragma once

#include "game/message/messages/to_player/insurance_result.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceResultWinTest : public InsuranceTestSetup {
public:
  PlayerInsuranceResultWinTest() {
    startRound();
    addMessage(std::make_shared<InsuranceResultMessage>("Player", "Win"));
    addResponseMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Win"));
  }

  std::string getName() const override {
    return "PlayerInsuranceResultWinTest";
  }
};
