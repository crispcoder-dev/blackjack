# Configuration

The project has no `.env` file. Settings come from `.blackjack-config`, command-line flags and one CMake option. The defaults are in `src/config/config.cpp`.

## `.blackjack-config`

An INI-style file in the project root. Lines starting with `#` or `;` are comments. Only `bj_multi` reads it. It passes each value to the process it starts as a command-line flag. Running `bj_game`, `bj_player` or `bj_cli` directly skips the file, and the flags or the defaults apply instead.

| Section | Field | Default | Meaning |
|---|---|---|---|
| `[Game]` | `GAME_LOG_LEVEL` | `INFO` | Log level for `bj_game` |
| `[Game]` | `GAME_LOG_PATH` | `logs/game_process.log` | Log file for `bj_game` |
| `[Game]` | `GAME_UNIX_SOCKET_PATH` | `tmp/bj-game` | Socket that `bj_game` listens on |
| `[Player]` | `PLAYER_LOG_LEVEL` | `INFO` | Log level for `bj_player` |
| `[Player]` | `PLAYER_LOG_PATH` | `logs/player_process.log` | Log file for `bj_player` |
| `[Player]` | `PLAYER_UNIX_SOCKET_PATH` | `tmp/bj-player` | Socket that `bj_player` listens on |
| `[CLI]` | `CLI_LOG_LEVEL` | `INFO` | Log level for `bj_cli` |
| `[CLI]` | `CLI_LOG_PATH` | `logs/cli_process.log` | Log file for `bj_cli` |
| `[CLI]` | `CLI_UNIX_SOCKET_PATH` | `tmp/bj-cli` | Socket path for `bj_cli` |

Log levels are `ERROR`, `WARN`, `DEBUG` and `INFO`. Any other value is read as `INFO`. Known issue 25 in `known-issues.md` explains why `DEBUG` currently logs less than `INFO`.

## Command-line flags

`bj_game`, `bj_player` and `bj_cli` take these flags, in the form `--flag=value`:

| Flag | `bj_game` | `bj_player` | `bj_cli` |
|---|---|---|---|
| `--log-level` | its log level | its log level | its log level |
| `--log-path` | its log file | its log file | its log file |
| `--socket-path` | its own socket | its own socket | its own socket |
| `--peer-socket-path` | not used | the Game socket to connect to | the Player socket to connect to |

`bj_single` takes no flags.

## Build option

| CMake option | Default | Meaning |
|---|---|---|
| `BJ_BUILD_GUI` | `OFF` | Also build the SFML GUI (`bj_gui`). Needs the system graphics libraries listed in `README.md`. |

## Not configurable yet

These values are hardcoded. Moving them into config is on the roadmap.

| Value | Current | Where |
|---|---|---|
| Minimum bet | 25 | `src/game/handlers/wager.h` |
| Maximum bet | 1000 | `src/game/handlers/wager.h` |
| Starting balance | 1000 | `src/player/player.h` |
| Starting wager | 25 | `src/player/wager_control.h` |
