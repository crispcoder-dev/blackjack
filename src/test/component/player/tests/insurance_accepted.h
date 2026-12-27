#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceAcceptedTest : public InsuranceTestSetup {
public:
  PlayerInsuranceAcceptedTest() {
    startRound();
    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");
  }

  std::string getName() const override {
    return "PlayerInsuranceAcceptedTest";
  }
};
