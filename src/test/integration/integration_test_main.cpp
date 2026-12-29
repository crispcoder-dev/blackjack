#include "test/integration/game_drops_silent_connection.h"
#include "test/integration/multi_game_no_random_failure.h"
#include "test/integration/multi_game_socket_missing_folder.h"
#include "test/integration/multi_malformed_config.h"
#include "test/integration/multi_missing_config.h"
#include "test/integration/multi_player_socket_missing_folder.h"
#include "test/integration/multi_quit_right_after_launch.h"
#include "test/integration/multi_valid_config.h"
#include "test/integration/player_alone_keeps_running.h"
#include "test/integration/processes_started_in_wrong_order.h"
#include <csignal>
#include <iostream>
#include <memory>
#include <vector>

int main() {
  // Writing to a bj_multi that already exited must not kill the test run.
  signal(SIGPIPE, SIG_IGN);

  std::vector<std::shared_ptr<Test>> all_tests{
    std::make_shared<MultiMissingConfigExitsBeforeSpawnTest>(),
    std::make_shared<MultiMalformedConfigExitsBeforeSpawnTest>(),
    std::make_shared<MultiValidConfigStartsChildrenTest>(),
    std::make_shared<MultiValidConfigGameLogHasNoRandomFailureTest>(),
    std::make_shared<PlayerAloneKeepsRunningTest>(),
    std::make_shared<ProcessesStartedInWrongOrderStillWorkTest>(),
    std::make_shared<MultiQuitRightAfterLaunchShutsDownAllTest>(),
    std::make_shared<MultiGameSocketInMissingFolderExitsFastTest>(),
    std::make_shared<MultiPlayerSocketInMissingFolderStopsGameTest>(),
    std::make_shared<GameDropsConnectionThatSendsNoNameTest>(),
  };

  bool any_failed = false;
  for (const auto &test : all_tests) {
    if (test->run()) {
      std::cout << test->getName() << " passed\n";
    } else {
      std::cout << test->getName() << " failed\n";
      any_failed = true;
    }
  }

  return any_failed;
}
