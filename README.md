# Blackjack

A blackjack game written in C++11, built as a multi-process system on top of a small message-passing engine. The game logic, the player, and the interfaces are separate subsystems that communicate over Unix sockets.

This is a personal project for practicing C++ and system design. It is not intended for real-money use; it is for entertainment and learning only.

## Status

- **Working:** core game rules, CLI client, unit tests
- **In progress:** SFML GUI (table and seats are drawn; wiring to the game is ongoing), and polling for player connections so players can join and leave seats.

## Architecture

The code is split into a generic **engine** and blackjack-specific **subsystems**.

- **Engine:** provides subsystems, message receivers, and a tick loop. It knows nothing about blackjack. Engine-level messages are limited to things like quit, restart, and set-interface-state.
- **Subsystems:** each owns one job (game logic, player, CLI, and so on) and defines its own message kinds. A small `kind` class based on string literals lets each subsystem declare its messages without a global enum.
- **State machines:** states accept or reject messages by kind.
- **IPC:** the game, player, and CLI run as separate processes and talk over Unix domain sockets. 
- **Shuffling:** a Fisher-Yates shuffle driven by a cryptographically secure RNG (OpenSSL).
- **Logging:** buffered logger that flushes on errors rather than on every write.

Each subsystem has its own test harness, and there are unit tests for the CLI and the other components. 

## Requirements

- A C++11 compiler (GCC or Clang)
- CMake and Ninja (for the CMake build)
- OpenSSL development headers
- SFML 3.1.0, only for the GUI build: bundled or installed separately

## Building

### With CMake

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### With the shell scripts (GCC)

Run these from the project root:

```bash
source ./env.sh      # set environment variables
./target.sh          # build the game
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
## Tests

After building with CMake:

```bash
./build/bj_unit_tests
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
cmake -S . -B build --fresh
```

or just 

```bash
rm -rf ./build
```

## Project layout

| Path | Contents |
|---|---|
| `src/` | Engine and subsystem source |
| `includes/` | Headers |
| `design/` | Design documents |
| `notes/` | Development notes |
| `scripts/` | Build and helper scripts |
| `Lato/` | Fonts used by the GUI |

## Goals

- Practice C++ project design and modern tooling (CMake, clang-tidy, clang-format, unit testing).
- Build a clean separation between a reusable engine and game-specific logic.
- Offer both a terminal interface and an SFML GUI.