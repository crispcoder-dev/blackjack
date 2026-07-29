#include "config.h"

namespace Config {

bjlogger::LL GAME_LOG_LEVEL = bjlogger::INFO;
bjlogger::LL PLAYER_LOG_LEVEL = bjlogger::INFO;
bjlogger::LL CLI_LOG_LEVEL = bjlogger::INFO;

std::string GAME_LOG_PATH = "logs/game_process.log";
std::string PLAYER_LOG_PATH = "logs/player_process.log";
std::string CLI_LOG_PATH = "logs/cli_process.log";

std::string GAME_UNIX_SOCKET_PATH = "tmp/bj-game";
std::string PLAYER_UNIX_SOCKET_PATH = "tmp/bj-player";
std::string CLI_UNIX_SOCKET_PATH = "tmp/bj-cli";

bjlogger::LL ParseLogLevel(const std::string &s) {
  if (s == "DEBUG") {
    return bjlogger::DEBUG;
  }

  if (s == "WARN") {
    return bjlogger::WARN;
  }

  if (s == "ERROR") {
    return bjlogger::ERROR;
  }

  return bjlogger::INFO;
}

} // namespace Config
