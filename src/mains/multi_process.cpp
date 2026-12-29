#include "config/launcher_config.h"
#include "utils/arg_parser.h"
#include <cerrno>
#include <climits>
#include <csignal>
#include <cstring>
#include <iostream>
#include <map>
#include <ostream>
#include <string>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace {

// The folder holding this executable, or "" if it cannot be read. bj_game,
// bj_player and bj_cli are built into the same folder.
std::string OwnFolder() {
  char buf[PATH_MAX];
  const ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
  if (len <= 0) {
    return "";
  }
  const std::string exe(buf, static_cast<size_t>(len));
  const size_t slash = exe.rfind('/');
  if (slash == std::string::npos) {
    return "";
  }
  return exe.substr(0, slash);
}

pid_t SpawnProcess(const std::string &path, std::vector<std::string> args) {
  const pid_t parent = getpid();
  pid_t pid = fork();
  if (pid < 0) {
    std::cerr << "fork() failed: " << std::strerror(errno) << std::endl;
    return -1;
  }

  if (pid == 0) {
    // If bj_multi is killed, the kernel kills this child too, so none is
    // left running without its launcher. The setting survives exec. If
    // bj_multi died before the call, no signal is sent, so check for that.
    prctl(PR_SET_PDEATHSIG, SIGKILL);
    if (getppid() != parent) {
      _exit(1);
    }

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
const int kExitGraceMs = 2000;
const int kExitPollIntervalMs = 10;
const int kStopGraceMs = 500;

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

// Waits up to timeout_ms for every listed child to exit by itself. Children
// that exit are removed from the list.
void WaitForExit(std::vector<pid_t> &pids, int timeout_ms) {
  for (int waited = 0; !pids.empty() && waited <= timeout_ms; waited += kExitPollIntervalMs) {
    for (auto it = pids.begin(); it != pids.end();) {
      if (waitpid(*it, nullptr, WNOHANG) == *it) {
        it = pids.erase(it);
      } else {
        ++it;
      }
    }
    if (!pids.empty()) {
      usleep(kExitPollIntervalMs * 1000);
    }
  }
}

// Asks a child that was already started to stop, and waits for it. A child
// that has not exited shortly after SIGTERM is killed.
void StopProcess(pid_t pid) {
  if (pid <= 0) {
    return;
  }
  kill(pid, SIGTERM);
  std::vector<pid_t> pending{pid};
  WaitForExit(pending, kStopGraceMs);
  if (!pending.empty()) {
    kill(pid, SIGKILL);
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

  // The children are looked for beside bj_multi unless --bin-dir says
  // otherwise, so the launcher starts the binaries it was built with from
  // any build folder.
  const std::string bin_dir = utils::get_arg(argc, argv, "--bin-dir", OwnFolder());
  if (bin_dir.empty()) {
    std::cerr << "No folder to start bj_game, bj_player and bj_cli from: --bin-dir is empty, or the folder holding "
                 "bj_multi could not be read. Pass --bin-dir=<folder>."
              << std::endl;
    return 1;
  }

  const std::string game_socket = config["Game.GAME_UNIX_SOCKET_PATH"];
  const std::string player_socket = config["Player.PLAYER_UNIX_SOCKET_PATH"];

  // A socket file left behind by an earlier run would make the waits below
  // return at once. Each server also removes its own stale file before binding.
  unlink(game_socket.c_str());
  unlink(player_socket.c_str());

  pid_t game_pid = SpawnProcess(bin_dir + "/bj_game",
                                {
                                    "--log-level=" + config["Game.GAME_LOG_LEVEL"],
                                    "--log-path=" + config["Game.GAME_LOG_PATH"],
                                    "--socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                });

  if (game_pid > 0 && !WaitUntilListening("bj_game", game_pid, game_socket)) {
    return 1;
  }

  pid_t player_pid = SpawnProcess(bin_dir + "/bj_player",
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

  pid_t cli_pid = SpawnProcess(bin_dir + "/bj_cli",
                               {
                                   "--log-level=" + config["CLI.CLI_LOG_LEVEL"],
                                   "--log-path=" + config["CLI.CLI_LOG_PATH"],
                                   "--socket-path=" + config["CLI.CLI_UNIX_SOCKET_PATH"],
                                   "--peer-socket-path=" + config["Player.PLAYER_UNIX_SOCKET_PATH"],
                               });

  if (game_pid < 0 || player_pid < 0 || cli_pid < 0) {
    std::cerr << "One or more child processes failed to spawn." << std::endl;
    StopProcess(game_pid);
    StopProcess(player_pid);
    StopProcess(cli_pid);
    return 1;
  }

  // The three processes make up one game, so the run ends when any of them
  // does. A quit normally reaches all three; the rest get a moment to exit by
  // themselves and are then stopped, so bj_multi never waits on a child that
  // did not hear the quit.
  std::vector<pid_t> running{game_pid, player_pid, cli_pid};
  int status = 0;
  pid_t first = -1;
  do {
    first = waitpid(-1, &status, 0);
  } while (first < 0 && errno == EINTR);
  if (first < 0) {
    std::cerr << "waitpid() failed: " << std::strerror(errno) << std::endl;
    for (pid_t pid : running) {
      StopProcess(pid);
    }
    return 1;
  }
  for (auto it = running.begin(); it != running.end(); ++it) {
    if (*it == first) {
      running.erase(it);
      break;
    }
  }

  WaitForExit(running, kExitGraceMs);
  const bool had_to_stop = !running.empty();
  for (pid_t pid : running) {
    const std::string name = pid == game_pid ? "bj_game" : pid == player_pid ? "bj_player" : "bj_cli";
    std::cerr << name << " did not exit within " << kExitGraceMs / 1000
              << " seconds of the game ending and was stopped." << std::endl;
    StopProcess(pid);
  }

  const bool first_exit_clean = WIFEXITED(status) && WEXITSTATUS(status) == 0;
  return (first_exit_clean && !had_to_stop) ? 0 : 1;
}
