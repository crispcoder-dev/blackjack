# Configuration

The project has no `.env` file. Settings come from `blackjack-config.json`, command-line flags and one CMake option.

## `blackjack-config.json`

A JSON file in the project root. Only `bj_multi` reads it. It passes each value to the process it starts as a command-line flag. Every field below must be present with a string value: if the file is missing, the JSON is malformed, or a field is missing or not a string, `bj_multi` prints the problem (the path, the line and column, or the `Section.FIELD`) and exits with 1 before starting any process.

Running `bj_game`, `bj_player` or `bj_cli` directly skips the file, and their flags or the defaults in `src/config/config.h` apply instead.

| Section | Field | Value in the file | Default when run directly | Meaning |
|---|---|---|---|---|
| `Game` | `GAME_LOG_LEVEL` | `INFO` | `INFO` | Log level for `bj_game` |
| `Game` | `GAME_LOG_PATH` | `logs/game_process.log` | `logs/game_process.log` | Log file for `bj_game` |
| `Game` | `GAME_UNIX_SOCKET_PATH` | `./tmp/bj-game` | `tmp/bj-game` | Socket that `bj_game` listens on |
| `Player` | `PLAYER_LOG_LEVEL` | `INFO` | `INFO` | Log level for `bj_player` |
| `Player` | `PLAYER_LOG_PATH` | `logs/player_process.log` | `logs/player_process.log` | Log file for `bj_player` |
| `Player` | `PLAYER_UNIX_SOCKET_PATH` | `./tmp/bj-player` | `tmp/bj-player` | Socket that `bj_player` listens on |
| `CLI` | `CLI_LOG_LEVEL` | `INFO` | `INFO` | Log level for `bj_cli` |
| `CLI` | `CLI_LOG_PATH` | `logs/cli_process.log` | `logs/cli_process.log` | Log file for `bj_cli` |
| `CLI` | `CLI_UNIX_SOCKET_PATH` | `./tmp/bj-cli` | `tmp/bj-cli` | Socket path for `bj_cli` |

Log levels, from least to most output, are `ERROR`, `WARN`, `INFO` and `DEBUG`. Each level includes the ones before it, so `DEBUG` logs everything. Names are case-sensitive; any other value is read as `INFO`. The only `WARN` line today is the one for a message the current state does not accept; nothing logs at `DEBUG` yet. If a log file can't be opened, only `ERROR` lines are written, to stderr.

The file is read with nlohmann/json (see `dependencies.md`), in `src/config/launcher_config.h`.

## `.blackjack-config`

The older INI-style file with the same settings. It is kept in the repo, but nothing reads it any more. Changes made only here have no effect.

## Command-line flags

`bj_game`, `bj_player` and `bj_cli` take these flags, in the form `--flag=value`:

| Flag | `bj_game` | `bj_player` | `bj_cli` |
|---|---|---|---|
| `--log-level` | its log level | its log level | its log level |
| `--log-path` | its log file | its log file | its log file |
| `--socket-path` | its own socket | its own socket | its own socket |
| `--peer-socket-path` | not used | the Game socket to connect to | the Player socket to connect to |

`bj_multi` takes two flags:

| Flag | Default | Meaning |
|---|---|---|
| `--config` | `blackjack-config.json` | The config file to read, relative to the current directory |
| `--bin-dir` | The folder `bj_multi` itself is in | The folder to start `bj_game`, `bj_player` and `bj_cli` from. A relative value is relative to the current directory. If it is empty, or the default folder cannot be read, `bj_multi` prints an error and exits 1. |

`bj_single` takes no flags.

## Build option

| CMake option | Default | Meaning |
|---|---|---|
| `BJ_BUILD_GUI` | `OFF` | Also build the SFML GUI (`bj_gui`). Downloads and compiles SFML 3.1.0 on the first configure, so it needs a network connection, and the system graphics libraries listed in `README.md`. |

## Not configurable yet

These values are hardcoded. Moving them into config is on the roadmap.

| Value | Current | Where |
|---|---|---|
| Minimum bet | 25 | `src/game/handlers/wager.h` |
| Maximum bet | 1000 | `src/game/handlers/wager.h` |
| Starting balance | 1000 | `src/player/player.h` |
| Starting wager | 25 | `src/player/wager_control.h` |
| Reconnect retry interval | 200 ms | `src/engine/multi_process/message/sender.h` |
| `bj_multi` wait for a child's socket | 5 seconds, checked every 10 ms | `src/mains/multi_process.cpp` |
| `bj_multi` wait for the other children to exit after the first one does | 2 seconds, checked every 10 ms | `src/mains/multi_process.cpp` |
| `bj_multi` wait after SIGTERM before SIGKILL | 500 ms | `src/mains/multi_process.cpp` |
| Time a new connection has to send its handshake name before it is disconnected | 5 seconds, counted from when it was accepted | `src/ipc/blackjack_handshake.h` |
