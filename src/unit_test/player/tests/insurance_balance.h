#pragma once

#include "bjlogger.h"
#include "cli/message/messages/to_player/change_wager.h"
#include "cli/message/messages/to_player/insurance.h"
#include "cli/message/messages/to_player/play.h"
#include "game/message/messages/to_player/insurance_result.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/wager_response.h"
#include "interface/pi_msg.h"
#include "unit_test/player/harness.h"
#include "unit_test/test.h"
#include <memory>
#include <string>

// Plays one round with the given wager, accepts insurance, applies the
// insurance result and then a hand outcome. Checks the balance the player
// reports in the hand outcome display message. Scripted tests only compare
// message kinds, so the body is checked here directly.
class InsuranceBalanceTest : public Test {
public:
  InsuranceBalanceTest(const std::string &wager,
                       const std::string &insurance_result,
                       const std::string &expected_body)
      : wager_(wager), insurance_result_(insurance_result), expected_body_(expected_body) {}

  bool run() override {
    PlayerTestHarness harness;
    harness.setupPlayer();

    if (wager_ != "25") {
      harness.send(std::make_shared<ChangeWagerMessage>("Player", wager_));
    }
    harness.send(std::make_shared<PlayMessage>("Player", ""));
    harness.send(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    harness.send(std::make_shared<InsuranceMessage>("Player", "Accepted"));
    harness.send(std::make_shared<InsuranceResultMessage>("Player", insurance_result_));

    // Drop everything sent so far, only the hand outcome matters.
    harness.drainInterfaceQueue();
    harness.drainGameQueue();

    harness.send(std::make_shared<LoseMessage>("Player", "0|0|0"));

    for (const auto &msg : harness.drainInterfaceQueue()) {
      if (msg->kind() == pi_msg::DisplayHandOutcome) {
        if (msg->getBody() == expected_body_) {
          return true;
        }
        logger.LOG(bjlogger::ERROR, getName() + " expected hand outcome '" + expected_body_ + "' but got '" + msg->getBody() + "'");
        return false;
      }
    }
    logger.LOG(bjlogger::ERROR, getName() + " no hand outcome message received");
    return false;
  }

private:
  std::string wager_;
  std::string insurance_result_;
  std::string expected_body_;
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
