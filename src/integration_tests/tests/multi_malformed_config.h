#pragma once

#include "integration_tests/process_helpers.h"
#include "unit_test/test.h"
#include <string>

// A config file with broken JSON: bj_multi must print where the parse failed,
// exit 1, and not start any child process.
class MultiMalformedConfigExitsBeforeSpawnTest : public Test {
public:
  std::string getName() const override {
    return "MultiMalformedConfigExitsBeforeSpawn";
  }

  bool run() override {
    testutil::TempDir dir("malformed");
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string game_log = dir.file("game.log");
    std::string game_sock = dir.file("g.sock");
    testutil::WriteFile(cfg, "{ \"Game\": {");

    testutil::Multi multi(cfg, out, err, false);
    int code = -1;
    if (!multi.Wait(3000, code) || code != 1) {
      return false;
    }
    std::string text = testutil::ReadFile(err);
    if (text.find("line") == std::string::npos) {
      return false;
    }
    return !testutil::FileExists(game_log) && !testutil::FileExists(game_sock);
  }
};
