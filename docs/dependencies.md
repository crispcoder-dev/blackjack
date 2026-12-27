# Dependencies

## Libraries

| Dependency | Used by | Why |
|---|---|---|
| nlohmann/json 3.12.0 | `bj_multi` | Reads `blackjack-config.json`. It is a single header that works in C++11, is MIT-licensed, actively maintained and fuzzed by Google's OSS-Fuzz, and reports parse errors with the line and column and missing keys by name. The header is kept at `includes/nlohmann/json.hpp` with its license (`includes/nlohmann/LICENSE.MIT`), so the build finds it through the existing `includes/` path, with no package to install. Debian and Ubuntu packages lag at 3.11.3, another reason to keep a pinned copy. Its SHA-256 matches the one published with the v3.12.0 release: `aaf127c04cb31c406e5b04a63f1ae89369fccde6d8fa7cdda1ed4f32dfc5de63`. |
| SFML 3.1.0 | GUI only | A small 2D graphics and windowing library for drawing the table. It is not kept in the repo: when `BJ_BUILD_GUI` is on, CMake's `FetchContent` downloads the source from `https://github.com/SFML/SFML.git` at commit `8835b6b955c96fa1ad1278a8dae6f05c4143effc` (the 3.1.0 tag), builds only the graphics, window and system modules, and links them statically into `bj_gui`. Building from source means it works on any architecture and does not depend on the machine a prebuilt binary came from; the cost is a network connection for the first configure. SFML in turn downloads SheenBidi 3.0.0 the same way, and uses the system's FreeType and HarfBuzz. SFML 3 requires C++17, so only the GUI target uses C++17. It also needs the system graphics libraries listed in `README.md`. |

The engine, the game logic and the IPC layer use only the C++11 standard library, POSIX (Unix domain sockets, `fork`/`execv`) and one Linux system call: the deck shuffle reads its random bytes from the kernel's CSPRNG with `getrandom` (Linux 3.17 and glibc 2.25 or newer). This replaced OpenSSL's `RAND_bytes`, which was seeded from the same kernel source, so the core targets link against no library outside the repo. The test runner is written in the project (`src/unit_test/`) and has no test framework dependency.

## Tools

| Tool | Why |
|---|---|
| CMake 3.20 or newer | The only build system. Builds every target, downloads SFML for the GUI, and writes `compile_commands.json` for clangd. |
| Ninja | The CMake generator used in the build commands. It is faster than Make for incremental builds. |
| GCC or Clang | Any C++11 compiler for the core targets, and C++17 for the GUI. |

## Assets

| Asset | Why |
|---|---|
| Lato font (`Lato/`) | The GUI's text font. It is licensed under the SIL Open Font License (`Lato/OFL.txt`). |
