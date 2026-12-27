#pragma once

#include "integration_tests/process_helpers.h"
#include "unit_test/test.h"
#include <string>
#include <vector>

// bj_game shuffles its deck at startup, which calls getrandom. With a valid
// config, bj_multi must exit 0 and the game log must not report a getrandom
// failure.
class MultiValidConfigGameLogHasNoRandomFailureTest : public Test {
public:
  std::string getName() const override {
    return "MultiValidConfigGameLogHasNoRandomFailure";
  }

  bool run() override {
    testutil::TempDir dir("norandfail");
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string game_log = dir.file("game.log");
    std::vector<std::string> expect;
    expect.push_back(game_log);
    expect.push_back(dir.file("player.log"));
    expect.push_back(dir.file("cli.log"));
    expect.push_back(dir.file("g.sock"));
    expect.push_back(dir.file("p.sock"));
    dir.file("c.sock"); // tracked for cleanup only
    testutil::WriteFile(cfg, testutil::BuildConfig(dir.path()));

    testutil::Multi multi(cfg, out, err, true);
    if (!multi.started()) {
      return false;
    }
    if (!testutil::WaitForFiles(expect, 5000)) {
      return false;
    }

    // The CLI drops input sent before its prompt is active, so send "q"
    // again until the process exits or the deadline passes.
    int code = -1;
    bool exited = false;
    for (int attempt = 0; attempt < 10 && !exited; ++attempt) {
      multi.SendLine("q");
      exited = multi.Wait(1000, code);
    }
    if (!exited || code != 0) {
      return false;
    }

    // "Starting Game Process..." is logged before the Game constructor runs.
    // "Exiting Game Process..." is logged after the main loop, which only
    // starts once the constructor (and its shuffle) has finished, so seeing
    // it shows the shuffle ran without the process dying.
    const std::string log = testutil::ReadFile(game_log);
    return log.find("Starting Game Process...") != std::string::npos &&
           log.find("Exiting Game Process...") != std::string::npos &&
           log.find("getrandom failed") == std::string::npos;
  }
};
