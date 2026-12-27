#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

class PlayerInsuranceRejectedTest : public InsuranceTestSetup {
public:
  PlayerInsuranceRejectedTest() {
    startRound();
    send(std::make_shared<InsuranceMessage>("Player", "Rejected"))
        .expect("Game", gp_msg::InsuranceResponse, "Rejected");
  }

  std::string getName() const override {
    return "PlayerInsuranceRejectedTest";
  }
};
