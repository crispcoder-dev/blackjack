#include "config/launcher_config.h"
#include "utils/arg_parser.h"
#include <cerrno>
#include <cstring>
#include <iostream>
#include <map>
#include <ostream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace {

pid_t SpawnProcess(const std::string &path, std::vector<std::string> args) {
  pid_t pid = fork();
  if (pid < 0) {
    std::cerr << "fork() failed: " << std::strerror(errno) << std::endl;
    return -1;
  }

  if (pid == 0) {
    std::vector<char *> argv;
    argv.push_back(const_cast<char *>(path.c_str()));
    for (auto &a : args) {
      argv.push_back(const_cast<char *>(a.c_str()));
    }
    argv.push_back(nullptr);

    execv(path.c_str(), argv.data());
    std::cerr << "execv(" << path << ") failed: " << std::strerror(errno) << std::endl;
    _exit(127);
  }

  return pid;
}

} // namespace

int main(int argc, char **argv) {
  const std::string config_path = utils::get_arg(argc, argv, "--config", "blackjack-config.json");

  // Stop before starting any process: a missing or partial config would
  // otherwise pass empty flags that replace the children's defaults.
  std::map<std::string, std::string> config;
  std::string error;
  if (!LoadLauncherConfig(config_path, config, error)) {
    std::cerr << error << std::endl;
    return 1;
  }

  pid_t game_pid = SpawnProcess("./build/bj_game",
                                {
                                    "--log-level=" + config["Game.GAME_LOG_LEVEL"],
                                    "--log-path=" + config["Game.GAME_LOG_PATH"],
                                    "--socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                });

  usleep(100000);

  pid_t player_pid = SpawnProcess("./build/bj_player",
                                  {
                                      "--log-level=" + config["Player.PLAYER_LOG_LEVEL"],
                                      "--log-path=" + config["Player.PLAYER_LOG_PATH"],
                                      "--socket-path=" + config["Player.PLAYER_UNIX_SOCKET_PATH"],
                                      "--peer-socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                  });

  usleep(100000);

  pid_t cli_pid = SpawnProcess("./build/bj_cli",
                               {
                                   "--log-level=" + config["CLI.CLI_LOG_LEVEL"],
                                   "--log-path=" + config["CLI.CLI_LOG_PATH"],
                                   "--socket-path=" + config["CLI.CLI_UNIX_SOCKET_PATH"],
                                   "--peer-socket-path=" + config["Player.PLAYER_UNIX_SOCKET_PATH"],
                               });

  if (game_pid < 0 || player_pid < 0 || cli_pid < 0) {
    std::cerr << "One or more child processes failed to spawn." << std::endl;
    return 1;
  }

  int status;
  waitpid(game_pid, &status, 0);
  waitpid(player_pid, &status, 0);
  waitpid(cli_pid, &status, 0);

  return 0;
}
