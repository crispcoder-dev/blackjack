#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace {

std::map<std::string, std::string> ParseConfigFile(const std::string &path) {
  std::map<std::string, std::string> values;
  std::ifstream file(path);
  if (!file.is_open()) {
    std::cerr << "Failed to open config file: " << path << std::endl;
    return values;
  }

  std::string section, line;
  while (std::getline(file, line)) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
      continue;
    }
    size_t end = line.find_last_not_of(" \t\r\n");
    line = line.substr(start, end - start + 1);

    if (line.empty() || line[0] == '#' || line[0] == ';') {
      continue;
    }

    if (line.front() == '[' && line.back() == ']') {
      section = line.substr(1, line.size() - 2);
      continue;
    }

    size_t eq = line.find('=');
    if (eq == std::string::npos) {
      continue;
    }

    std::string key = line.substr(0, eq);
    std::string value = line.substr(eq + 1);
    if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
      value = value.substr(1, value.size() - 2);
    }

    values[section + "." + key] = value;
  }

  return values;
}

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
  auto config = ParseConfigFile(".blackjack-config");

  pid_t game_pid = SpawnProcess("./build/blackjack_game",
                                {
                                    "--log-level=" + config["Game.GAME_LOG_LEVEL"],
                                    "--log-path=" + config["Game.GAME_LOG_PATH"],
                                    "--socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                });

  usleep(100000);

  pid_t player_pid = SpawnProcess("./build/blackjack_player",
                                  {
                                      "--log-level=" + config["Player.PLAYER_LOG_LEVEL"],
                                      "--log-path=" + config["Player.PLAYER_LOG_PATH"],
                                      "--socket-path=" + config["Player.PLAYER_UNIX_SOCKET_PATH"],
                                      "--peer-socket-path=" + config["Game.GAME_UNIX_SOCKET_PATH"],
                                  });

  usleep(100000);

  pid_t cli_pid = SpawnProcess("./build/blackjack_cli",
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
