#include <iostream>
#include <memory>

// Game test interfaces
#include "game_test.h"

// Scripted game tests
#include "blackjack_push_test.h"
#include "blackjack_win_test.h"
#include "bust_test.h"
#include "double_down_test.h"
#include "empty_wager_test.h"
#include "hit_test.h"
#include "insurance_test.h"
#include "lose_test.h"
#include "max_wager_test.h"
#include "min_wager_test.h"
#include "nan_wager_test.h"
#include "negative_wager_test.h"
#include "push_test.h"
#include "split_test.h"
#include "stand_test.h"
#include "surrender_test.h"
#include "win_test.h"
#include "zero_wager_test.h"

// Reactive game tests
#include "reshuffle_deck_test.h"

// Deck tests
#include "chi_squared_shuffle_test.h"
#include "distribution_shuffle_test.h"
#include "lossless_shuffle_test.h"

#include "bjlogger.h"
bjlogger::Logger logger("logs/game_test_runtime.log", bjlogger::INFO);

int main(int argc, char **argv) {

  std::vector<std::shared_ptr<GameTest>> all_tests{
    // Scripted game tests
    std::make_shared<ZeroWagerTest>(),
    std::make_shared<EmptyWagerTest>(),
    std::make_shared<NegativeWagerTest>(),
    std::make_shared<NaNWagerTest>(),
    std::make_shared<MaxWagerTest>(),
    std::make_shared<MinWagerTest>(),
    std::make_shared<StandTest>(),
    std::make_shared<HitTest>(),
    std::make_shared<DoubleDownTest>(),
    std::make_shared<SplitTest>(),
    std::make_shared<InsuranceTest>(),
    std::make_shared<SurrenderTest>(),
    std::make_shared<WinTest>(),
    std::make_shared<LoseTest>(),
    std::make_shared<PushTest>(),
    std::make_shared<BustTest>(),
    std::make_shared<BlackjackWinTest>(),
    std::make_shared<BlackjackPushTest>(),

    // Reactive game tests
    std::make_shared<ReshuffleDeckTest>(),

    // Deck tests
    std::make_shared<DistributionShuffleTest>(),
    std::make_shared<ChiSquaredPosition0Test>(),
    std::make_shared<LosslessShuffleTest>(),
  };

  logger.LOG(bjlogger::INFO, "-------Game Unit Tests-------");
  bool any_failed = false;
  for (const auto &test : all_tests) {
    if (!test->run()) {
      std::cout << test->getName() << " failed\n";
      any_failed = true;
    }
  }

  return any_failed;
}
