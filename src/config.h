#pragma once

#include "bjlogger.h"
#include <string>

namespace Config {
const bjlogger::LL GAME_LOG_LEVEL = bjlogger::INFO;
const bjlogger::LL PLAYER_LOG_LEVEL = bjlogger::INFO;
const bjlogger::LL CLI_LOG_LEVEL = bjlogger::INFO;

const std::string GAME_LOG_PATH = "logs/game_process.log";
const std::string PLAYER_LOG_PATH = "logs/player_process.log";
const std::string CLI_LOG_PATH = "logs/cli_process.log";

const std::string GAME_UNIX_SOCKET_PATH = "/tmp/bj-game";
const std::string PLAYER_UNIX_SOCKET_PATH = "/tmp/bj-player";
const std::string CLI_UNIX_SOCKET_PATH = "/tmp/bj-cli";

}; // namespace Config
