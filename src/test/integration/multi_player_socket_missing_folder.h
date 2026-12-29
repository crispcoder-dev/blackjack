#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>

// The Player's socket path is in a folder that does not exist, so bj_player
// cannot open its socket. bj_multi must say so, stop bj_game, exit 1 quickly,
// not start the CLI, and leave no process behind.
class MultiPlayerSocketInMissingFolderStopsGameTest : public Test {
public:
  std::string getName() const override {
    return "MultiPlayerSocketInMissingFolderStopsGame";
  }

  bool run() override {
    testutil::TempDir dir("noplayersockdir");
    std::string cfg = dir.file("config.json");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string game_log = dir.file("game.log");
    std::string cli_log = dir.file("cli.log");
    dir.file("player.log");
    dir.file("g.sock");
    dir.file("c.sock");
    const std::string bad_sock = dir.path() + "/no_such_dir/p.sock";

    // BuildConfig puts the Player socket at <dir>/p.sock; point it elsewhere.
    std::string json = testutil::BuildConfig(dir.path());
    const std::string good = dir.path() + "/p.sock";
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
    // The group being gone shows bj_game was stopped.
    bool ok = exited && code == 1 && testutil::WaitGroupGone(group, 2000);
    testutil::KillGroup(group); // on every path
    if (!ok) {
      return false;
    }

    const std::string expected = "bj_player exited before opening its socket at " + bad_sock + ".";
    return testutil::ReadFile(err).find(expected) != std::string::npos &&
           testutil::FileExists(game_log) && !testutil::FileExists(cli_log);
  }
};
