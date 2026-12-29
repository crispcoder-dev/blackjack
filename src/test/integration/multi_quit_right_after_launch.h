#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>

// A "q" typed immediately after launching bj_multi, before the children are
// up, must still shut everything down. This used to hang about 1 run in 10
// before bj_multi waited for each child's socket. bj_multi must exit 0, all
// three children must have logged their exit line, and no process may be left.
// The bug was a race, so one run rarely shows it. The scenario runs 20 times
// and the test fails on the first round that fails.
class MultiQuitRightAfterLaunchShutsDownAllTest : public Test {
public:
  std::string getName() const override {
    return "MultiQuitRightAfterLaunchShutsDownAll";
  }

  bool run() override {
    for (int round = 0; round < kRounds; ++round) {
      if (!runOnce(round)) {
        return false;
      }
    }
    return true;
  }

private:
  static const int kRounds = 20;

  bool runOnce(int round) {
    testutil::TempDir dir("quitearly" + std::to_string(round));
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string game_log = dir.file("game.log");
    std::string player_log = dir.file("player.log");
    std::string cli_log = dir.file("cli.log");
    dir.file("g.sock");
    dir.file("p.sock");
    dir.file("c.sock");
    testutil::WriteFile(cfg, testutil::BuildConfig(dir.path()));

    testutil::Multi multi(cfg, out, err, true);
    if (!multi.started()) {
      return false;
    }
    pid_t group = multi.group();

    // Send "q" at once, with no wait for the children, and send it again
    // until bj_multi exits (up to 10 s): the CLI drops a line it reads before
    // its prompt is active.
    int code = -1;
    bool exited = multi.SendLineUntilExit("q", 10000, code);

    bool ok = exited && code == 0;
    if (ok) {
      ok = testutil::WaitGroupGone(group, 3000);
    }
    testutil::KillGroup(group); // on every path
    if (!ok) {
      return false;
    }

    return testutil::ReadFile(game_log).find("Exiting Game Process...") != std::string::npos &&
           testutil::ReadFile(player_log).find("Exiting Player Process...") != std::string::npos &&
           testutil::ReadFile(cli_log).find("Exiting CLI Process...") != std::string::npos;
  }
};
