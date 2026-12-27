#include "integration_tests/tests/multi_game_no_random_failure.h"
#include "integration_tests/tests/multi_malformed_config.h"
#include "integration_tests/tests/multi_missing_config.h"
#include "integration_tests/tests/multi_valid_config.h"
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
