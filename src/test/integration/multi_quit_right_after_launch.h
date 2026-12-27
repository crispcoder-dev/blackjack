#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>

// A "q" typed immediately after launching bj_multi, before the children are
// up, must still shut everything down. This used to hang about 1 run in 10
// before bj_multi waited for each child's socket. bj_multi must exit 0, all
// three children must have logged their exit line, and no process may be left.
class MultiQuitRightAfterLaunchShutsDownAllTest : public Test {
public:
  std::string getName() const override {
    return "MultiQuitRightAfterLaunchShutsDownAll";
  }

  bool run() override {
    testutil::TempDir dir("quitearly");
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

    // Send "q" at once and keep sending it: the CLI drops input until its
    // prompt is active.
    int code = -1;
    bool exited = false;
    for (int attempt = 0; attempt < 200 && !exited; ++attempt) { // about 10 s
      multi.SendLine("q");
      exited = multi.Wait(0, code);
    }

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
