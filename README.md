# Blackjack

A blackjack game written in C++17, built as a multi-process system on top of a small message-passing engine. The game logic, the player, and the interfaces are separate subsystems that communicate over Unix sockets.

This is a personal project for practicing C++ and system design. It is not intended for real-money use; it is for entertainment and learning only.

Author: crispcoder

## Status

What works today is listed in [`docs/features.md`](docs/features.md). Work in progress and planned work are in [`docs/roadmap.md`](docs/roadmap.md), and known bugs in [`docs/known-issues.md`](docs/known-issues.md).

## Architecture

The code is split into a generic **engine** and blackjack-specific **subsystems**.

-   **Engine:** provides subsystems, message receivers, and a tick loop. It knows nothing about blackjack. Engine-level messages are limited to things like quit, restart, and set-interface-state.
-   **Subsystems:** each owns one job (game logic, player, CLI, and so on) and defines its own message kinds. A small `kind` class based on string literals lets each subsystem declare its messages without a global enum.
-   **State machines:** states accept or reject messages by kind.
-   **IPC:** the game, player, and CLI run as separate processes and talk over Unix domain sockets.
-   **Shuffling:** a Fisher-Yates shuffle driven by a cryptographically secure RNG (the Linux kernel's, read with `getrandom`).
-   **Logging:** one log file per process, filtered by level (`ERROR`, `WARN`, `INFO`, `DEBUG`, each including the ones before it) and flushed on every write. If the log file can't be opened, only errors are logged, to stderr.

Each subsystem has its own test harness. Tests come in three tiers under `src/test/`: unit tests of single pieces, component tests that drive one whole subsystem through its messages, and integration tests that start the real processes.

## Getting the code

```bash
git clone https://github.com/crispcoder-dev/blackjack.git
cd blackjack
```

Every command below is run from this `blackjack/` folder.

## Requirements

Built and tested on Linux. The processes use Unix domain sockets and `fork`/`execv`, so Windows is not supported.

The repo carries its own copies of nlohmann/json and the Lato font. What it expects from the system is the build tools and, for the GUI only, a network connection to download SFML and the graphics libraries that SFML links against.

### Core game and tests

A C++17 compiler, CMake 3.20 or newer and Ninja. The core targets link against nothing but the C++ standard library; the shuffle reads its random bytes from the kernel with `getrandom`, which needs Linux 3.17 and glibc 2.25 or newer.

Ubuntu/Debian:

```bash
sudo apt install build-essential cmake ninja-build git
```

Arch:

```bash
sudo pacman -S --needed base-devel cmake ninja git
```

### GUI (optional)

SFML 3.1.0 is not in the repo. When the GUI is enabled, CMake downloads its source from GitHub at a pinned commit, compiles it and links it statically into `bj_gui`. This needs `git` and a network connection the first time you configure; the download is kept in `build/_deps/`, so later builds work offline until `build/` is deleted.

SFML uses X11, Xrandr, Xcursor, Xi, udev, FreeType, HarfBuzz and OpenGL from the system, and compiling it needs their headers.

Ubuntu/Debian:

```bash
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libfreetype-dev libharfbuzz-dev libopengl-dev libgl-dev
```

Arch:

```bash
sudo pacman -S --needed libx11 libxrandr libxcursor libxi systemd-libs \
  freetype2 harfbuzz libglvnd
```

The project is C++17 throughout (the GUI needs it for SFML 3). The GUI also requires a display, so it won't run over plain SSH or in a headless container.

## Building

The project is built with CMake. The binaries go in `bin/`; `build/` holds the object files and the CMake and Ninja files. Configuring also creates `logs/` and `tmp/`, which the binaries need at run time.

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

To also build the GUI:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DBJ_BUILD_GUI=ON
cmake --build build
```

## Running

Run the game from the project root: the binaries write logs to `logs/`, and `bj_multi` puts its sockets in `tmp/`, both relative to the current directory.

### For multiprocess

```bash
./bin/bj_multi
```

`bj_multi` reads its settings from `blackjack-config.json`. Pass `--config=<path>` to use another file. It starts `bj_game`, `bj_player` and `bj_cli` from the folder it is in; pass `--bin-dir=<folder>` to use another folder. If `bj_multi` is killed, the three are stopped too. See `docs/config.md`.

The socket file `tmp/bj-game` can be left behind after quitting. It is removed on the next start.

### For single process

```bash
./bin/bj_single
```

### GUI (work in progress)

```bash
./bin/bj_gui
```

Requires a display and a CMake build with `-DBJ_BUILD_GUI=ON`. It loads its font from `Lato/`, so it must also be run from the project root.

## Tests

Unit tests (single pieces such as the shuffle, logger and config loader):

```bash
./bin/bj_unit_tests
```

Component tests drive the Game, Player and CLI subsystems one at a time through their messages, in one process with no sockets:

```bash
./bin/bj_component_tests
```

Integration tests start the real `bj_multi`, `bj_game`, `bj_player` and `bj_cli` processes, so they must run from the project root. The 10 tests take about 9 seconds. They cover config errors, a valid start and quit, a process started before its peer, the processes started in the wrong order, a quit right after launching `bj_multi`, `bj_multi` exiting 1 when `bj_game` cannot open its socket, `bj_multi` stopping the game when `bj_player` cannot open its socket, and `bj_game` disconnecting a connection that sends no name within 5 seconds:

```bash
./bin/bj_integration_tests
```

`ctest` runs all three (`unit_tests`, `component_tests`, `integration_tests`):

```bash
ctest --test-dir build --output-on-failure
```

## Logs

Logs are written to `logs/` when you build or run a target. `bj_single` logs only errors, so it writes nothing there in normal play. If a log file can't be opened (for example when the binary is run from a directory with no `logs/`), the process prints one line to stderr and logs only errors, to stderr. Nothing is written to stdout. To follow the game's runtime log live:

```bash
cd logs
tail -f <logfile name>
```

## Cleaning

```bash
rm -rf ./build ./bin
```

To also delete the logs and socket files:

```bash
rm -rf ./logs ./tmp
```

Run the CMake configure step again afterwards to recreate `logs/` and `tmp/`.

## Project layout

| Path        | Contents                                                |
| ----------- | ------------------------------------------------------- |
| `src/`      | Engine and subsystem source                             |
| `includes/` | Headers                                                 |
| `docs/`     | Architecture, features, roadmap, config, dependencies, known issues |
| `Lato/`     | Fonts used by the GUI                                   |

## Goals

-   Practice C++ project design and modern tooling (CMake, clang-tidy, clang-format, unit testing).
-   Build a clean separation between a reusable engine and game-specific logic.
-   Offer both a terminal interface and an SFML GUI.
