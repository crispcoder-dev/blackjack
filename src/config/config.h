#pragma once

#include "bjlogger.h"
#include <string>

// Default settings for bj_game, bj_player and bj_cli. Each main reads its
// command-line flags (see docs/config.md) and falls back to these. The socket
// paths are shared: bj_player connects to the Game socket, and bj_cli to the
// Player socket, so both sides must use the same default.
namespace config {

const char *const DEFAULT_GAME_LOG_LEVEL = "INFO";
const char *const DEFAULT_PLAYER_LOG_LEVEL = "INFO";
const char *const DEFAULT_CLI_LOG_LEVEL = "INFO";

const char *const DEFAULT_GAME_LOG_PATH = "logs/game_process.log";
const char *const DEFAULT_PLAYER_LOG_PATH = "logs/player_process.log";
const char *const DEFAULT_CLI_LOG_PATH = "logs/cli_process.log";

const char *const DEFAULT_GAME_UNIX_SOCKET_PATH = "tmp/bj-game";
const char *const DEFAULT_PLAYER_UNIX_SOCKET_PATH = "tmp/bj-player";
const char *const DEFAULT_CLI_UNIX_SOCKET_PATH = "tmp/bj-cli";

// Turns a level name into a log level. Anything unrecognised is INFO.
inline bjlogger::LL ParseLogLevel(const std::string &s) {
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

} // namespace config
