#include "message_queue.h"
#include "single_process_message_sender.h"
#include "test_runner.h"
#include <iostream>
#include <memory>

// GAME TESTS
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

#include "shuffle_test.h"

#include "bjlogger.h"
bjlogger::Logger logger("logs/game_test_runtime.log", bjlogger::INFO);

int main(int argc, char **argv) {
  logger.LOG(bjlogger::INFO, "Starting game unit test main...");

  // Using a shared single message sender that routes messages between test runner and game.
  std::shared_ptr<MessageSender> msg_sender = std::make_shared<SingleProcessMessageSender>();

  std::shared_ptr<MessageReceiver> test_runner_msg_receiver = std::make_shared<MessageQueue>("Player");
  std::shared_ptr<MessageReceiver> game_msg_receiver = std::make_shared<MessageQueue>("Game");
  msg_sender->registerReceiver(game_msg_receiver);
  msg_sender->registerReceiver(test_runner_msg_receiver);

  std::shared_ptr<TestRunner> test_runner = std::make_shared<TestRunner>(
      msg_sender,
      test_runner_msg_receiver,
      game_msg_receiver);

  test_runner->setName("Player");

  logger.LOG(bjlogger::INFO, "-------GAME UNIT TESTS------");

  std::vector<std::shared_ptr<Test>> game_tests{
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
  };

  bool any_failed = false;
  for (const auto &test : game_tests) {
    test_runner->setTest(test);
    if (test_runner->executeTest()) {
      std::cout << test->getName() + " failed" + "\n";
      any_failed = true;
    }
  }

  ShuffleTest shuffle_test;

  if (shuffle_test.testShuffleIsLossless()) {
    std::cout << "ShuffleIsLosslessTest failed\n";
    any_failed = true;
  }
  if (shuffle_test.testShuffleDistribution()) {
    std::cout << "ShuffleDistributionTest failed\n";
    any_failed = true;
  }

  return any_failed;
}
