#pragma once

#include "test/process_helpers.h"
#include "test/test.h"
#include <string>
#include <vector>

// Start bj_cli, then bj_player, then bj_game: the reverse of the right order.
// Each one must keep retrying until the one it connects to is listening, the
// game must still work (the CLI shows the main menu once) and "q" must end
// all three with exit code 0.
class ProcessesStartedInWrongOrderStillWorkTest : public Test {
public:
  std::string getName() const override {
    return "ProcessesStartedInWrongOrderStillWork";
  }

  bool run() override {
    testutil::TempDir dir("wrongorder");
    std::string game_log = dir.file("game.log");
    std::string player_log = dir.file("player.log");
    std::string cli_log = dir.file("cli.log");
    std::string game_sock = dir.file("g.sock");
    std::string player_sock = dir.file("p.sock");
    std::string cli_sock = dir.file("c.sock");
    std::string cli_out = dir.file("cli_out.txt");
    std::string cli_err = dir.file("cli_err.txt");
    std::string player_out = dir.file("player_out.txt");
    std::string player_err = dir.file("player_err.txt");
    std::string game_out = dir.file("game_out.txt");
    std::string game_err = dir.file("game_err.txt");

    std::vector<std::string> cli_args;
    cli_args.push_back("--log-level=INFO");
    cli_args.push_back("--log-path=" + cli_log);
    cli_args.push_back("--socket-path=" + cli_sock);
    cli_args.push_back("--peer-socket-path=" + player_sock);

    std::vector<std::string> player_args;
    player_args.push_back("--log-level=INFO");
    player_args.push_back("--log-path=" + player_log);
    player_args.push_back("--socket-path=" + player_sock);
    player_args.push_back("--peer-socket-path=" + game_sock);

    std::vector<std::string> game_args;
    game_args.push_back("--log-level=INFO");
    game_args.push_back("--log-path=" + game_log);
    game_args.push_back("--socket-path=" + game_sock);

    // 1. The CLI starts first and cannot reach the Player yet.
    testutil::Proc cli(BJ_CLI_PATH, cli_args, cli_out, cli_err, true);
    if (!cli.started() || !testutil::WaitForText(cli_log, "will keep retrying", 5000)) {
      return false;
    }

    // 2. The Player starts next and cannot reach the Game yet.
    testutil::Proc player(BJ_PLAYER_PATH, player_args, player_out, player_err, false);
    if (!player.started() || !testutil::WaitForFiles(std::vector<std::string>(1, player_sock), 5000) ||
        !testutil::WaitForText(player_log, "will keep retrying", 5000)) {
      return false;
    }

    // 3. The Game starts last.
    testutil::Proc game(BJ_GAME_PATH, game_args, game_out, game_err, false);
    if (!game.started() || !testutil::WaitForFiles(std::vector<std::string>(1, game_sock), 5000)) {
      return false;
    }

    // Wait until both links are up before quitting. A quit sent while the
    // Player has no connection to the Game is dropped (known-issues 49) and
    // the Game would never hear it.
    if (!testutil::WaitForText(game_log, "Player connected", 5000) ||
        !testutil::WaitForText(player_log, "Interface connected", 5000)) {
      return false;
    }

    // The CLI drops input sent before its prompt is active, so send "q"
    // again until it exits or the deadline passes.
    int cli_code = -1;
    bool cli_exited = false;
    for (int attempt = 0; attempt < 200 && !cli_exited; ++attempt) {
      cli.SendLine("q");
      cli_exited = cli.Wait(0, cli_code);
    }
    int player_code = -1;
    int game_code = -1;
    if (!cli_exited || cli_code != 0 || !player.Wait(5000, player_code) || player_code != 0 ||
        !game.Wait(5000, game_code) || game_code != 0) {
      return false;
    }

    return testutil::CountOccurrences(testutil::ReadFile(cli_out), "Main Menu:") == 1;
  }
};
