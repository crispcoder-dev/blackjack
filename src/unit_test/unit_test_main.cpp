#include <memory>

// Game test interfaces
#include "unit_test/game/test.h"

// Scripted game tests
#include "unit_test/game/tests/blackjack_push_test.h"
#include "unit_test/game/tests/blackjack_win_test.h"
#include "unit_test/game/tests/bust_test.h"
#include "unit_test/game/tests/double_down_test.h"
#include "unit_test/game/tests/empty_wager_test.h"
#include "unit_test/game/tests/hit_test.h"
#include "unit_test/game/tests/insurance_test.h"
#include "unit_test/game/tests/lose_test.h"
#include "unit_test/game/tests/max_wager_test.h"
#include "unit_test/game/tests/min_wager_test.h"
#include "unit_test/game/tests/nan_wager_test.h"
#include "unit_test/game/tests/negative_wager_test.h"
#include "unit_test/game/tests/push_test.h"
#include "unit_test/game/tests/split_test.h"
#include "unit_test/game/tests/stand_test.h"
#include "unit_test/game/tests/surrender_test.h"
#include "unit_test/game/tests/win_test.h"
#include "unit_test/game/tests/zero_wager_test.h"

// Reactive game tests
#include "unit_test/game/tests/reshuffle_deck_test.h"

// Deck tests
#include "unit_test/game/tests/chi_squared_shuffle_test.h"
#include "unit_test/game/tests/distribution_shuffle_test.h"
#include "unit_test/game/tests/lossless_shuffle_test.h"

// Scripted CLI tests
#include "unit_test/cli/tests/cash_in.h"
#include "unit_test/cli/tests/change_wager.h"
#include "unit_test/cli/tests/check_balance.h"
#include "unit_test/cli/tests/help.h"
#include "unit_test/cli/tests/play.h"
#include "unit_test/cli/tests/quit.h"
#include "unit_test/cli/tests/set_interface_phase.h"

#include "bjlogger.h"
bjlogger::Logger logger("logs/game_test_runtime.log", bjlogger::INFO);

int main(int argc, char **argv) {

  std::vector<std::shared_ptr<Test>> all_tests{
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

    // Scripted CLI tests
    std::make_shared<CashInTest>(),
    std::make_shared<ChangeWagerTest>(),
    std::make_shared<CheckBalanceTest>(),
    std::make_shared<HelpTest>(),
    std::make_shared<PlayTest>(),
    std::make_shared<QuitTest>(),
    std::make_shared<SetInterfacePhaseTest>(),
  };

  logger.LOG(bjlogger::INFO, "-------Unit Tests-------");
  bool any_failed = false;
  for (const auto &test : all_tests) {
    if (!test->run()) {
      std::cout << test->getName() << " failed\n";
      any_failed = true;
    }
  }

  return any_failed;
}
