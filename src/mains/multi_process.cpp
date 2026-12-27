#include "config/launcher_config.h"
#include "utils/arg_parser.h"
#include <cerrno>
#include <csignal>
#include <cstring>
#include <iostream>
#include <map>
#include <ostream>
#include <string>
#include <sys/stat.h>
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

const int kSocketWaitTimeoutMs = 5000;
const int kSocketPollIntervalMs = 10;

// Waits for the process pid to bind its listening socket, which shows as a
// socket file at socket_path. The next process connects to that socket, and a
// message sent before the link is up is dropped, so each process is started
// only once the one it connects to is listening.
//
// Returns false if the process exited before opening its socket. If the file
// has not appeared after the timeout, prints a warning and returns true: the
// next process retries its connection on its own.
bool WaitUntilListening(const std::string &name, pid_t pid, const std::string &socket_path) {
  for (int waited = 0; waited <= kSocketWaitTimeoutMs; waited += kSocketPollIntervalMs) {
    struct stat st;
    if (stat(socket_path.c_str(), &st) == 0 && S_ISSOCK(st.st_mode)) {
      return true;
    }

    int status;
    if (waitpid(pid, &status, WNOHANG) == pid) {
      std::cerr << name << " exited before opening its socket at " << socket_path << "." << std::endl;
      return false;
    }

    usleep(kSocketPollIntervalMs * 1000);
  }

  std::cerr << name << " did not open its socket at " << socket_path << " within "
            << kSocketWaitTimeoutMs / 1000 << " seconds. Starting the next process anyway; it will keep retrying."
            << std::endl;
  return true;
}

// Asks a child that was already started to stop, and waits for it.
void StopProcess(pid_t pid) {
  if (pid > 0) {
    kill(pid, SIGTERM);
    waitpid(pid, nullptr, 0);
  }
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

  const std::string game_socket = config["Game.GAME_UNIX_SOCKET_PATH"];
  const std::string player_socket = config["Player.PLAYER_UNIX_SOCKET_PATH"];

  // A socket file left behind by an earlier run would make the waits below
  // return at once. Each server also removes its own stale file before binding.
  unlink(game_socket.c_str());
  unlink(player_socket.c_str());

  pid_t game_pid = SpawnProcess("./build/bj_game",
                                {
                                    "--log-level=" + config["Game.GAME_LOG_LEVEL"],
                                    "--log-path=" + config["Game.GAME_LOG_PATH"],
                                    "--socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                });

  if (game_pid > 0 && !WaitUntilListening("bj_game", game_pid, game_socket)) {
    return 1;
  }

  pid_t player_pid = SpawnProcess("./build/bj_player",
                                  {
                                      "--log-level=" + config["Player.PLAYER_LOG_LEVEL"],
                                      "--log-path=" + config["Player.PLAYER_LOG_PATH"],
                                      "--socket-path=" + config["Player.PLAYER_UNIX_SOCKET_PATH"],
                                      "--peer-socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                  });

  if (player_pid > 0 && !WaitUntilListening("bj_player", player_pid, player_socket)) {
    StopProcess(game_pid);
    return 1;
  }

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
