# Blackjack

A blackjack game written in C++11, built as a multi-process system on top of a small message-passing engine. The game logic, the player, and the interfaces are separate subsystems that communicate over Unix sockets.

This is a personal project for practicing C++ and system design. It is not intended for real-money use; it is for entertainment and learning only.

## Status

-   **Working:** core game rules, CLI client, unit tests
-   **In progress:** SFML GUI (table and seats are drawn; wiring to the game is ongoing), and polling for player connections so players can join and leave seats.

## Architecture

The code is split into a generic **engine** and blackjack-specific **subsystems**.

-   **Engine:** provides subsystems, message receivers, and a tick loop. It knows nothing about blackjack. Engine-level messages are limited to things like quit, restart, and set-interface-state.
-   **Subsystems:** each owns one job (game logic, player, CLI, and so on) and defines its own message kinds. A small `kind` class based on string literals lets each subsystem declare its messages without a global enum.
-   **State machines:** states accept or reject messages by kind.
-   **IPC:** the game, player, and CLI run as separate processes and talk over Unix domain sockets.
-   **Shuffling:** a Fisher-Yates shuffle driven by a cryptographically secure RNG (OpenSSL).
-   **Logging:** one log file per process, filtered by level and flushed on every write.

Each subsystem has its own test harness, and there are unit tests for the CLI and the other components.

## Requirements

Core game and tests (Ubuntu/Debian):

```bash
sudo apt install build-essential cmake ninja-build libssl-dev git
```

GUI (optional). SFML 3.1.0 is bundled in `SFML-3.1.0/` for Linux x86_64, but it needs these system packages:

```bash
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libfreetype-dev libharfbuzz-dev libopengl-dev libgl-dev
```

The game and engine are C++11. The GUI requires C++17 (an SFML 3 requirement) and a display, so it won't run over plain SSH or in a headless container.

## Building

### With CMake

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

To also build the GUI:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBJ_BUILD_GUI=ON
cmake --build build
```

### With the shell scripts (GCC)

Run these from the project root:

```bash
source ./env.sh      # set environment variables
./single_process.sh          # build the game
./multi_process.sh          # build the game
./gui.sh             # build with the GUI enabled
./unit_test.sh       # build the unit tests
```

## Running

### For multiprocess

```bash
./build/bj_multi
```

### For single process

```bash
./build/bj_single
```

### GUI (work in progress)

```bash
./build/bj_gui
```

Requires a display and a build with `-DBJ_BUILD_GUI=ON`.

## Tests

After building with CMake:

```bash
./build/bj_unit_tests
```

```bash
ctest --test-dir build --output-on-failure
```

After building with scripts:

```bash
./build/unit_test
```

## Logs

Logs are written to `logs/` when you build or run a target. To follow the game's runtime log live:

```bash
cd logs
tail -f <logfile name>
```

## Cleaning

After building with scripts:

```bash
source ./env.sh
./clean.sh
```

After building with CMake:

```bash
rm -rf ./build
```

## Project layout

| Path        | Contents                                                |
| ----------- | ------------------------------------------------------- |
| `src/`      | Engine and subsystem source                             |
| `includes/` | Headers                                                 |
| `design/`   | Design documents                                        |
| `notes/`    | Development notes                                       |
| `scripts/`  | Build and helper scripts                                |
| `Lato/`     | Fonts used by the GUI                                   |
| SFML-3.1.0/ | Bundled SFML 3.1.0 headers and libraries (Linux x86_64) |

## Goals

-   Practice C++ project design and modern tooling (CMake, clang-tidy, clang-format, unit testing).
-   Build a clean separation between a reusable engine and game-specific logic.
-   Offer both a terminal interface and an SFML GUI.
