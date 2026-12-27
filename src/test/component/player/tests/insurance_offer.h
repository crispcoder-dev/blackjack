#pragma once

#include "game/message/messages/to_player/insurance_offer.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceOfferTest : public InsuranceTestSetup {
public:
  PlayerInsuranceOfferTest() {
    // Gets player to play state
    startRound();
    // Game sending insurance offer, player asks the interface for the choice
    send(std::make_shared<InsuranceOfferMessage>("Player", ""))
        .expect("Interface", pi_msg::RequestInsurance);
  }

  std::string getName() const override {
    return "PlayerInsuranceOfferTest";
  }
};
