#pragma once

#include "game/message/messages/to_player/insurance_offer.h"
#include "player/message/messages/to_interface/request_insurance.h"
#include "unit_test/player/tests/insurance_setup.h"

class PlayerInsuranceOfferTest : public InsuranceTestSetup {
public:
  PlayerInsuranceOfferTest() {
    // Gets player to play state
    startRound();
    // Game sending insurance offer
    addMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    // Player sending request insurance to interface
    addResponseMessage(std::make_shared<RequestInsuranceMessage>("Interface", ""));
  }

  std::string getName() const override {
    return "PlayerInsuranceOfferTest";
  }
};
