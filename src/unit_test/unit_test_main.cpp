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
bjlogger::Logger logger("logs/game_test_runtime.log",
                        bjlogger::LOG_LEVEL::INFO);

int main(int argc, char **argv) {
  logger.LOG(bjlogger::LOG_LEVEL::INFO,
             "Loading test runner and game tests...");

  // Using a shared single message sender that routes messages between test
  // runner and game.
  std::shared_ptr<MessageSender> msg_sender =
      std::make_shared<SingleProcessMessageSender>();

  std::shared_ptr<MessageReceiver> test_runner_msg_receiver =
      std::make_shared<MessageQueue>("Player");

  std::shared_ptr<MessageReceiver> game_msg_receiver =
      std::make_shared<MessageQueue>("Game");

  // Register receivers with sender
  msg_sender->registerReceiver(game_msg_receiver);
  msg_sender->registerReceiver(test_runner_msg_receiver);

  std::shared_ptr<TestRunner> test_runner = std::make_shared<TestRunner>(
      msg_sender, test_runner_msg_receiver, game_msg_receiver);

  // For this test, test runner is the player testing the game subsystem
  test_runner->setName("Player");

  logger.LOG(bjlogger::LOG_LEVEL::INFO, "-------GAME UNIT TESTS------");

  // Wager Tests
  std::shared_ptr<Test> zero_wager_test = std::make_shared<ZeroWagerTest>();
  test_runner->setTest(zero_wager_test);
  test_runner->executeTest();

  std::shared_ptr<Test> empty_wager_test = std::make_shared<EmptyWagerTest>();
  test_runner->setTest(empty_wager_test);
  test_runner->executeTest();

  std::shared_ptr<Test> neg_wager_test = std::make_shared<NegativeWagerTest>();
  test_runner->setTest(neg_wager_test);
  test_runner->executeTest();

  std::shared_ptr<Test> nan_wager_test = std::make_shared<NaNWagerTest>();
  test_runner->setTest(nan_wager_test);
  test_runner->executeTest();

  std::shared_ptr<Test> max_wager_test = std::make_shared<MaxWagerTest>();
  test_runner->setTest(max_wager_test);
  test_runner->executeTest();

  std::shared_ptr<Test> min_wager_test = std::make_shared<MinWagerTest>();
  test_runner->setTest(min_wager_test);
  test_runner->executeTest();

  // Stand Tests
  std::shared_ptr<Test> empty_stand_test = std::make_shared<StandTest>();
  test_runner->setTest(empty_stand_test);
  test_runner->executeTest();

  // Hit Tests
  std::shared_ptr<Test> empty_hit_test = std::make_shared<HitTest>();
  test_runner->setTest(empty_hit_test);
  test_runner->executeTest();

  // Double Down Tests
  std::shared_ptr<Test> double_down_test = std::make_shared<DoubleDownTest>();
  test_runner->setTest(double_down_test);
  test_runner->executeTest();

  // Split Tests
  std::shared_ptr<Test> split_test = std::make_shared<SplitTest>();
  test_runner->setTest(split_test);
  test_runner->executeTest();

  // Insurance Tests
  std::shared_ptr<Test> insurance_test = std::make_shared<InsuranceTest>();
  test_runner->setTest(insurance_test);
  test_runner->executeTest();

  // Surrender Tests
  std::shared_ptr<Test> surrender_test = std::make_shared<SurrenderTest>();
  test_runner->setTest(surrender_test);
  test_runner->executeTest();

  // WinTest
  std::shared_ptr<Test> win_test = std::make_shared<WinTest>();
  test_runner->setTest(win_test);
  test_runner->executeTest();

  // LoseTest
  std::shared_ptr<Test> lose_test = std::make_shared<LoseTest>();
  test_runner->setTest(lose_test);
  test_runner->executeTest();

  // PushTest
  std::shared_ptr<Test> push_test = std::make_shared<PushTest>();
  test_runner->setTest(push_test);
  test_runner->executeTest();

  // BustTest
  std::shared_ptr<Test> bust_test = std::make_shared<BustTest>();
  test_runner->setTest(bust_test);
  test_runner->executeTest();

  // Blackjack Tests
  std::shared_ptr<Test> blackjack_win_test =
      std::make_shared<BlackjackWinTest>();
  test_runner->setTest(blackjack_win_test);
  test_runner->executeTest();

  // Blackjack with push test
  std::shared_ptr<Test> blackjack_push_test =
      std::make_shared<BlackjackPushTest>();
  test_runner->setTest(blackjack_push_test);
  test_runner->executeTest();

  logger.LOG(bjlogger::LOG_LEVEL::INFO, "...finished game tests");

  return 0;
}
