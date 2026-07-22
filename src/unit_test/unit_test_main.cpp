#include "message_queue.h"
#include "single_process_message_sender.h"
#include "test_runner.h"
#include <memory>

// GAME TESTS
#include "empty_wager_test.h"
#include "max_wager_test.h"
#include "min_wager_test.h"
#include "nan_wager_test.h"
#include "negative_wager_test.h"
#include "zero_wager_test.h"

#include "blackjack_push_test.h"
#include "blackjack_win_test.h"
#include "bust_test.h"
#include "double_down_test.h"
#include "hit_test.h"
#include "insurance_test.h"
#include "lose_test.h"
#include "push_test.h"
#include "split_test.h"
#include "stand_test.h"
#include "surrender_test.h"
#include "win_test.h"

// Include logger for logging test results
#include "bjlogger.h"
bjlogger::Logger logger("logs/game_test_runtime.log", bjlogger::INFO);

int main(int argc, char **argv) {
  logger.LOG(bjlogger::INFO, "Loading test runner and game tests...");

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

  // Wager Tests
  test_runner->setTest(std::make_shared<ZeroWagerTest>());
  test_runner->executeTest();

  test_runner->setTest(std::make_shared<EmptyWagerTest>());
  test_runner->executeTest();

  test_runner->setTest(std::make_shared<NegativeWagerTest>());
  test_runner->executeTest();

  test_runner->setTest(std::make_shared<NaNWagerTest>());
  test_runner->executeTest();

  test_runner->setTest(std::make_shared<MaxWagerTest>());
  test_runner->executeTest();

  test_runner->setTest(std::make_shared<MinWagerTest>());
  test_runner->executeTest();

  // Stand Tests
  test_runner->setTest(std::make_shared<StandTest>());
  test_runner->executeTest();

  // Hit Tests
  test_runner->setTest(std::make_shared<HitTest>());
  test_runner->executeTest();

  // Double Down Tests
  test_runner->setTest(std::make_shared<DoubleDownTest>());
  test_runner->executeTest();

  // Split Tests
  test_runner->setTest(std::make_shared<SplitTest>());
  test_runner->executeTest();

  // Insurance Tests
  test_runner->setTest(std::make_shared<InsuranceTest>());
  test_runner->executeTest();

  // Surrender Tests
  test_runner->setTest(std::make_shared<SurrenderTest>());
  test_runner->executeTest();

  // WinTest
  test_runner->setTest(std::make_shared<WinTest>());
  test_runner->executeTest();

  // LoseTest
  test_runner->setTest(std::make_shared<LoseTest>());
  test_runner->executeTest();

  // PushTest
  test_runner->setTest(std::make_shared<PushTest>());
  test_runner->executeTest();

  // BustTest
  test_runner->setTest(std::make_shared<BustTest>());
  test_runner->executeTest();

  // Blackjack Tests
  test_runner->setTest(std::make_shared<BlackjackWinTest>());
  test_runner->executeTest();

  // Blackjack with push test
  test_runner->setTest(std::make_shared<BlackjackPushTest>());
  test_runner->executeTest();

  logger.LOG(bjlogger::INFO, "...finished game tests");

  return 0;
}
