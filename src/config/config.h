#pragma once

#include "bjlogger.h"
#include <string>

namespace config {

extern bjlogger::LL GAME_LOG_LEVEL;
extern bjlogger::LL PLAYER_LOG_LEVEL;
extern bjlogger::LL CLI_LOG_LEVEL;

extern std::string GAME_LOG_PATH;
extern std::string PLAYER_LOG_PATH;
extern std::string CLI_LOG_PATH;

extern std::string GAME_UNIX_SOCKET_PATH;
extern std::string PLAYER_UNIX_SOCKET_PATH;
extern std::string CLI_UNIX_SOCKET_PATH;

bjlogger::LL ParseLogLevel(const std::string &s);

} // namespace config
