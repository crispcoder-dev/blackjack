#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>

// The Game's socket path is in a folder that does not exist, so bj_game
// cannot open its socket. bj_multi must say so, exit 1 quickly, not start the
// Player or CLI, and leave no process behind.
class MultiGameSocketInMissingFolderExitsFastTest : public Test {
public:
  std::string getName() const override {
    return "MultiGameSocketInMissingFolderExitsFast";
  }

  bool run() override {
    testutil::TempDir dir("nosockdir");
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string player_log = dir.file("player.log");
    std::string cli_log = dir.file("cli.log");
    dir.file("game.log");
    dir.file("p.sock");
    dir.file("c.sock");
    const std::string bad_sock = dir.path() + "/no_such_dir/g.sock";

    // BuildConfig puts the Game socket at <dir>/g.sock; point it elsewhere.
    std::string json = testutil::BuildConfig(dir.path());
    const std::string good = dir.path() + "/g.sock";
    size_t pos = json.find(good);
    if (pos == std::string::npos) {
      return false;
    }
    json.replace(pos, good.size(), bad_sock);
    testutil::WriteFile(cfg, json);

    testutil::Multi multi(cfg, out, err, false);
    if (!multi.started()) {
      return false;
    }
    pid_t group = multi.group();

    int code = -1;
    bool exited = multi.Wait(3000, code);
    bool ok = exited && code == 1 && testutil::WaitGroupGone(group, 2000);
    testutil::KillGroup(group); // on every path
    if (!ok) {
      return false;
    }

    const std::string expected = "bj_game exited before opening its socket at " + bad_sock + ".";
    return testutil::ReadFile(err).find(expected) != std::string::npos &&
           !testutil::FileExists(player_log) && !testutil::FileExists(cli_log);
  }
};
