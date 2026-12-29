#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>
#include <unistd.h>
#include <vector>

// bj_player started with no Game listening must keep running and keep
// retrying (it used to crash). The failed connect is logged once, not on
// every retry. To show it really retries, bj_game is then started on the
// socket the Player was pointed at, and the Player must connect to it.
class PlayerAloneKeepsRunningTest : public Test {
public:
  std::string getName() const override {
    return "PlayerAloneKeepsRunning";
  }

  bool run() override {
    testutil::TempDir dir("playeralone");
    std::string log = dir.file("player.log");
    std::string sock = dir.file("p.sock");
    std::string out = dir.file("out.txt");
    std::string err = dir.file("err.txt");
    std::string game_sock = dir.file("g.sock"); // nothing listens here until the Game starts
    std::string game_log = dir.file("game.log");
    std::string game_out = dir.file("game_out.txt");
    std::string game_err = dir.file("game_err.txt");

    std::vector<std::string> args;
    args.push_back("--log-level=INFO");
    args.push_back("--log-path=" + log);
    args.push_back("--socket-path=" + sock);
    args.push_back("--peer-socket-path=" + game_sock);
    testutil::Proc player(BJ_PLAYER_PATH, args, out, err, false);
    if (!player.started()) {
      return false;
    }

    if (!testutil::WaitForFiles(std::vector<std::string>(1, sock), 5000)) {
      return false;
    }
    if (!testutil::WaitForText(log, "will keep retrying", 5000)) {
      return false;
    }

    // The retry interval is 200 ms, so this spans several more attempts.
    usleep(1000 * 1000);

    if (!player.Alive()) {
      return false;
    }
    if (testutil::CountOccurrences(testutil::ReadFile(log), "failed to connect") != 1) {
      return false;
    }

    // Start the Game. A Player that gave up after one try would never connect.
    std::vector<std::string> game_args;
    game_args.push_back("--log-level=INFO");
    game_args.push_back("--log-path=" + game_log);
    game_args.push_back("--socket-path=" + game_sock);
    testutil::Proc game(BJ_GAME_PATH, game_args, game_out, game_err, false);
    if (!game.started()) {
      return false;
    }
    return testutil::WaitForText(game_log, "Player connected", 5000);
  }
};
