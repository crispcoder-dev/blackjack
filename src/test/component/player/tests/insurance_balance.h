#pragma once

#include "cli/message/messages/to_player/insurance.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "interface/gp_msg.h"
#include "interface/pi_msg.h"
#include "test/component/player/tests/insurance_setup.h"
#include <memory>
#include <string>

// Plays one round with the given wager, accepts insurance, applies the
// insurance result and then a hand outcome. Checks the balance the player
// reports in the hand outcome display message.
class InsuranceBalanceTest : public InsuranceTestSetup {
public:
  InsuranceBalanceTest(const std::string &wager,
                       const std::string &insurance_result,
                       const std::string &expected_body) {
    startRound(wager);

    send(std::make_shared<InsuranceMessage>("Player", "Accepted"))
        .expect("Game", gp_msg::InsuranceResponse, "Accepted");

    send(std::make_shared<InsuranceResultMessage>("Player", insurance_result))
        .expect("Interface", pi_msg::DisplayInsuranceResult, insurance_result);

    send(std::make_shared<LoseMessage>("Player", "0|0|0"))
        .expect("Interface", pi_msg::DisplayHandOutcome, expected_body);
  }
};

class PlayerInsuranceWinOddWagerBalanceTest : public InsuranceBalanceTest {
public:
  PlayerInsuranceWinOddWagerBalanceTest() : InsuranceBalanceTest("25", "Win", "Lose|0|999") {}

  std::string getName() const override {
    return "PlayerInsuranceWinOddWagerBalanceTest";
  }
};

class PlayerInsuranceLoseOddWagerBalanceTest : public InsuranceBalanceTest {
public:
  PlayerInsuranceLoseOddWagerBalanceTest() : InsuranceBalanceTest("25", "Lose", "Lose|0|963") {}

  std::string getName() const override {
    return "PlayerInsuranceLoseOddWagerBalanceTest";
  }
};

class PlayerInsuranceWinEvenWagerBalanceTest : public InsuranceBalanceTest {
public:
  PlayerInsuranceWinEvenWagerBalanceTest() : InsuranceBalanceTest("600", "Win", "Lose|0|1000") {}

  std::string getName() const override {
    return "PlayerInsuranceWinEvenWagerBalanceTest";
  }
};
