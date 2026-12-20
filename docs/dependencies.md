# Dependencies

## Libraries

| Dependency | Used by | Why |
|---|---|---|
| OpenSSL (`libssl-dev`) | Game | The deck shuffle needs a cryptographically secure random source. OpenSSL's `RAND_bytes` provides one and is available on every Linux system. |
| SFML 3.1.0 | GUI only | A small 2D graphics and windowing library for drawing the table. It is bundled under `SFML-3.1.0/` (Linux x86_64) so the GUI builds without a system install. SFML 3 requires C++17, so only the GUI target uses C++17. It also needs the system graphics libraries listed in `README.md`. |

The engine, the game logic and the IPC layer use only the C++11 standard library and POSIX (Unix domain sockets, `fork`/`execv`). The test runner is written in the project (`src/unit_test/`) and has no test framework dependency.

## Tools

| Tool | Why |
|---|---|
| CMake 3.20 or newer | Builds every target, finds OpenSSL and SFML, and writes `compile_commands.json` for clangd. |
| Ninja | The CMake generator used in the build commands. It is faster than Make for incremental builds. |
| GCC or Clang | Any C++11 compiler for the core targets, and C++17 for the GUI. The shell scripts in `scripts/` call `g++`. |

## Assets

| Asset | Why |
|---|---|
| Lato font (`Lato/`) | The GUI's text font. It is licensed under the SIL Open Font License (`Lato/OFL.txt`). |
