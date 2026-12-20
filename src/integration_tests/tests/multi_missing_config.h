#pragma once

#include "integration_tests/process_helpers.h"
#include "unit_test/test.h"
#include <string>

// A config file that does not exist: bj_multi must print the path, exit 1,
// and not start any child process.
class MultiMissingConfigExitsBeforeSpawnTest : public Test {
public:
  std::string getName() const override {
    return "MultiMissingConfigExitsBeforeSpawn";
  }

  bool run() override {
    testutil::TempDir dir("missing");
    std::string cfg = dir.file("nope.json"); // never created
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    // Names the children would use if they were started.
    std::string game_log = dir.file("game.log");
    std::string game_sock = dir.file("g.sock");

    testutil::Multi multi(cfg, out, err, false);
    int code = -1;
    if (!multi.Wait(3000, code) || code != 1) {
      return false;
    }
    if (testutil::ReadFile(err).find(cfg) == std::string::npos) {
      return false;
    }
    return !testutil::FileExists(game_log) && !testutil::FileExists(game_sock);
  }
};
