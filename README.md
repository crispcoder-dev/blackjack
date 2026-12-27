# Blackjack

A blackjack game written in C++11, built as a multi-process system on top of a small message-passing engine. The game logic, the player, and the interfaces are separate subsystems that communicate over Unix sockets.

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
-   **Logging:** one log file per process, filtered by level and flushed on every write.

Each subsystem has its own test harness, and there are unit tests for the CLI and the other components.

## Getting the code

```bash
git clone https://github.com/crispcoder-dev/blackjack.git
cd blackjack
```

Every command below is run from this `blackjack/` folder.

## Requirements

Built and tested on Linux. The processes use Unix domain sockets and `fork`/`execv`, so Windows is not supported.

The repo carries its own copies of nlohmann/json, SFML 3.1.0 (Linux x86_64) and the Lato font. What it expects from the system is the build tools and, for the GUI only, the graphics libraries that the bundled SFML links against.

### Core game and tests

A C++11 compiler, CMake 3.20 or newer and Ninja. The core targets link against nothing but the C++ standard library; the shuffle reads its random bytes from the kernel with `getrandom`, which needs Linux 3.17 and glibc 2.25 or newer.

Ubuntu/Debian:

```bash
sudo apt install build-essential cmake ninja-build git
```

Arch:

```bash
sudo pacman -S --needed base-devel cmake ninja git
```

CMake and Ninja are not needed if you build with the shell scripts, which call `g++` directly.

### GUI (optional)

The bundled SFML libraries are shared objects that load X11, Xrandr, Xcursor, Xi, udev, FreeType, HarfBuzz and OpenGL from the system. The CMake build also needs the headers for them.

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

The game and engine are C++11. The GUI requires C++17 (an SFML 3 requirement) and a display, so it won't run over plain SSH or in a headless container.

## Building

CMake and the shell scripts produce the same binaries in `build/`, with the same names.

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

Run these from the project root. `env.sh` sets the paths the other scripts use, so source it first in each new shell. Always source it from the project root: it takes the current directory as the project root, so sourcing it anywhere else points every script at the wrong folder.

```bash
source ./scripts/env.sh
./scripts/single_process.sh   # builds bj_single
./scripts/multi_process.sh    # builds bj_multi, bj_game, bj_player and bj_cli
./scripts/gui.sh              # builds bj_gui
./scripts/unit_test.sh        # builds bj_unit_tests
```

Each script exits non-zero if a compile fails and writes the compiler output to `logs/`. `single_process.sh` and `multi_process.sh` also create `tmp/`, which `bj_multi` needs for its sockets.

## Running

Run the game from the project root: the binaries write logs to `logs/`, and `bj_multi` puts its sockets in `tmp/`, both relative to the current directory.

### For multiprocess

```bash
./build/bj_multi
```

`bj_multi` reads its settings from `blackjack-config.json`. Pass `--config=<path>` to use another file. See `docs/config.md`.

The socket file `tmp/bj-game` can be left behind after quitting. It is removed on the next start.

### For single process

```bash
./build/bj_single
```

### GUI (work in progress)

```bash
./build/bj_gui
```

Requires a display. `bj_gui` is only built by CMake with `-DBJ_BUILD_GUI=ON` or by `./scripts/gui.sh`. It loads its font from `Lato/`, so it must also be run from the project root.

## Tests

Unit tests:

```bash
./build/bj_unit_tests
```

Integration tests start the real `bj_multi`, `bj_game`, `bj_player` and `bj_cli` processes, so they only build with CMake and must run from the project root:

```bash
./build/bj_integration_tests
```

`ctest` runs both, and only works after a CMake build:

```bash
ctest --test-dir build --output-on-failure
```

## Logs

Logs are written to `logs/` when you build or run a target. To follow the game's runtime log live:

```bash
cd logs
tail -f <logfile name>
```

## Cleaning

After building with CMake:

```bash
rm -rf ./build
```

After building with the scripts. This also deletes `logs/` and `tmp/`:

```bash
source ./scripts/env.sh
./scripts/clean.sh
```

## Project layout

| Path        | Contents                                                |
| ----------- | ------------------------------------------------------- |
| `src/`      | Engine and subsystem source                             |
| `includes/` | Headers                                                 |
| `design/`   | Design documents                                        |
| `scripts/`  | Build and helper scripts                                |
| `docs/`     | Architecture, features, roadmap, config, dependencies, known issues |
| `Lato/`     | Fonts used by the GUI                                   |
| SFML-3.1.0/ | Bundled SFML 3.1.0 headers and libraries (Linux x86_64) |

## Goals

-   Practice C++ project design and modern tooling (CMake, clang-tidy, clang-format, unit testing).
-   Build a clean separation between a reusable engine and game-specific logic.
-   Offer both a terminal interface and an SFML GUI.
