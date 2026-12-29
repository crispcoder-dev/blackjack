# Roadmap

## In progress

### Wire the GUI to the game
The SFML table and seats are drawn but send and receive no messages yet. Needs the same message wiring the CLI already has to Player.

### Let players join and leave seats live
Seats are currently fixed when the game process starts. Players should be able to connect and disconnect while the game keeps running.

Intended design, once the rest is working: a single Game instance runs continuously and accepts connections at any time. It sends keep-alives, detects a player quitting or failing, forfeits that player's hands, clears the seat and waits for more players. `bj_multi` stays the single-player launcher: it ends the whole game when the player quits.

## Next

### Multi-deck shoe (up to 8 decks)
`Deck` only has `SingleDeck` (52 cards) and `DoubleDeck` (104 cards) today. The shoe should support up to 8 decks.

### Multihand and multiplayer tables
`Table`'s data model already supports multiple seats and multiple hands per seat, but nothing yet lets one player occupy more than one seat, or seats more than one distinct player at a time.

Intended design: multiplayer (more than one distinct player seated at a table at once) and multihand (up to 5 hands per player at a table), with splitting allowed up to 3 times per hand (i.e. up to 4 resulting hands from one original hand).

### Shared bank/ledger subsystem
Move the player balance out of each `Player` process and into a subsystem that can track balances for multiple players across sessions, instead of each player process holding its own in-memory balance.

### Independently restartable subsystems
Each subsystem (game, player, CLI) should be able to be shut down and restarted on its own, without taking the others down.

Proposed change, in three steps. It fixes known issues 22 (a lost peer is not noticed) and 49 (messages sent while a link is down are dropped), and is the first piece of the continuous game described under "Let players join and leave seats live". Not started.

The gap today: when a peer closes, `Connection` marks itself closed, but `UNIXSocketClient` never looks at that mark, so `isConnected()` stays true and the reconnect loop never runs again. On the server side `ConnectionRegistry` removes the closed connection, but nobody is told, so Game never learns that Player has gone. A write to a socket whose peer has closed raises `SIGPIPE`, which kills the process.

**Step 1: notice a lost link (transport only).**
- `src/ipc/connection.h`: mark the connection closed on a read error, not only on a clean close (a failed write already marks it, see "Outgoing messages are buffered"). Send with `MSG_NOSIGNAL` so a write to a closed socket returns an error instead of killing the process. Close the socket in the destructor, so one place owns it.
- `src/ipc/unix_socket/client.h`: in `pump()`, drop a connection that is marked closed. `isConnected()` then becomes false and the existing 200 ms retry takes over.
- `src/ipc/connection_registry.h`: keep removing closed connections.
- Result: a restarted peer is picked up again. A CLI reconnects to a restarted Player and shows its menu.

**Step 2: tell the subsystem, and react (issue 22).** Deliver two new engine messages into the subsystem's own queue, `engine.peer_connected` and `engine.peer_disconnected`, each carrying the peer's name. Handlers and states react to them like any other message, and the component test harness can drive them without sockets. Proposed reactions:

| Who | Lost peer | Reaction |
|---|---|---|
| Game | Player | Forfeit the hand in play, reset the table, go back to waiting for a player. Game keeps running. |
| Player | Game | Drop the round in progress, tell the CLI the game is unavailable, keep retrying. |
| Player | CLI | Abandon the round and wait for a CLI to connect again. |
| CLI | Player | Print "Lost connection, reconnecting…", accept only quit, show the menu again on reconnect. |

Keep-alives are not needed for this step: on a Unix socket the kernel reports a closed peer even after a crash. They are needed only for a peer that hangs without exiting. Under `bj_multi` nothing changes for the user, since the launcher still ends all three when one exits.

**Step 3: stop dropping messages (issue 49).** Gate input on link state instead of queueing messages:
- Player tells the CLI when its link to Game is up or down, using the step 2 messages.
- While the link is down, the CLI shows "Waiting for game…" and accepts only quit.
- A quit while the link is down ends Player and CLI locally. Game sees the connection close and resets, which step 2 handles.
- A send queue is avoided because it replays stale commands: a wager typed during an outage would be placed when the link returns. The "not connected, dropping" error stays as a logged last resort.

Open decisions:
1. When Player loses Game mid-round, is the wager lost or returned? Proposed: returned, since the hand was never settled.
2. A Player with no CLI: wait for a new CLI, or exit? Proposed: wait.
3. Step 3: gate or queue? Proposed: gate.

Tests: component tests for the step 2 and 3 reactions, and integration tests that kill one process and check the others.

### Config-driven game parameters and outcome logging
Move hardcoded values (minimum/maximum bet in `src/game/handlers/wager.h`, starting balance in `src/player/player.h`, starting wager in `src/player/wager_control.h`; listed in `config.md`) into config, and add a way to record win/loss outcomes per round.

## Completed

### Core game rules
Deal, hit, stand, double down, split, surrender, insurance, naturals, push and bust, with the dealer standing on every 17. The game runs as a state machine (`Start`, `Insurance`, `Wager`, `Deal`, `PlayerTurn`, `DealerTurn`, `Showdown`) in `src/game/`, with the rules in `RuleBook` (`src/game/rule_book.h`) and the table in `Table` (`src/game/table.h`). The deck is shuffled with Fisher-Yates driven by the Linux kernel's CSPRNG (`getrandom`, in `src/game/secure_random.h`) and reshuffles when fewer than half the cards remain.

### Player and CLI
The Player subsystem (`src/player/`) holds the balance (`Bank`) and the current wager (`WagerControl`) and translates between the interface and Game. The CLI (`src/cli/`) is a console interface that talks only to Player.

### Single- and multi-process modes
`bj_single` (`src/mains/single_process.cpp`) runs every subsystem in one process. `bj_multi` (`src/mains/multi_process.cpp`) reads `blackjack-config.json` and starts `bj_game`, `bj_player` and `bj_cli` as separate processes that talk over Unix domain sockets, using the transport, framing, codec and handshake in `src/ipc/`.

### Unit and step tests
`bj_unit_tests` (`src/test/unit/unit_test_main.cpp`) runs one test tree per subsystem. Game, Player and CLI tests use the step runner in `src/test/step/`, which sends a message and compares every message the subsystem sends back (count, order, recipient, kind and body). These tests were later split into unit, component and integration tiers (see "Tests split into unit, component and integration").

### Numbered main menu and `change wager <amount>`
The main menu lists its commands with numbers. A command is selected by its number, by the letter shown in brackets (`p`, `c`, `w`, `b`, `q`, `h`) or by its full name. `change wager` takes the amount on the same line (`3 100`, `w 100` or `change wager 100`) and no longer opens a second prompt. A missing, non-numeric or out-of-range amount is rejected with a message and nothing is sent to Player; before, an out-of-range amount was reported and then sent anyway. Lives in `MenuConsoleInputHandler` (`src/cli/handlers/console/menu.h`); the old second-prompt handler `src/cli/handlers/console/change_wager.h` is removed. Tests are in `src/test/component/cli/` (`change_wager*.h`, `menu_*.h`, `help.h`).

### `cash in <amount>` and numbered in-round prompts
`cash in` takes the amount on the same line (`2 100`, `c 100` or `cash in 100`), with the same rejections as `change wager`; the second-prompt handler `src/cli/handlers/console/cash_in.h` is removed, which also removes the prompt that could not be cancelled. The move prompt in a round lists the offered moves with fixed numbers (1 hit, 2 stand, 3 split, 4 surrender, 5 double down) and accepts the number, the bracketed letter or the full name; a move that is not on offer is rejected in the CLI instead of being sent to Player (`src/cli/handlers/console/request_choice.h`). The insurance prompt accepts `1`/`y`/`yes` and `2`/`n`/`no` (`src/cli/handlers/console/request_insurance.h`). A line typed while no prompt is active is dropped on purpose; `ConsoleInputRouter::submitLine` (`src/engine/console/input_router.h`) documents that and `CLIInputDroppedWhileWaitingTest` pins it. Tests are in `src/test/component/cli/` (`cash_in*.h`, `choice_*.h`, `insurance_selection.h`, `input_dropped_while_waiting.h`).

### Surrender offered against a dealer ace
`RuleBook::canSurrender` (`src/game/rule_book.h`) compared the dealer's up card against 11, but `Card::getValue()` counts an ace as 1, so surrender was never offered against a dealer ace. It now checks for 1 (ace) or 10. Step tests are in `src/test/component/game/`: `surrender_dealer_ace.h` (insurance declined: hard 16, soft hand, and a pair of eights with Split listed before Surrender), `surrender_dealer_ace_insurance.h` (insurance accepted and lost, surrender still offered), `dealer_stands_soft_17.h` and `dealer_draws_to_soft_17.h`. The last two pin the existing rule that the dealer stands on every 17, soft or hard. The rigged decks are in `src/test/component/game/decks/`, with the shared helper `deck_filler.h` (`appendRemainingCards` fills a deck out to 52 cards). `InsuranceTest` now expects Surrender in its menus.

### Kernel random source for the shuffle
The deck shuffle reads its random bytes from the Linux kernel with `getrandom(2)` instead of OpenSSL's `RAND_bytes`, so OpenSSL is no longer a dependency. `src/game/ssl_random.h` became `src/game/secure_random.h` and the class `OpenSSLRandom` became `SecureRandom`. `SecureRandom::randomBytes` takes an optional source function (the `SecureRandom::RandomSource` typedef, default `::getrandom`) so tests can substitute a fake. It retries on `EINTR` and on short reads. Any other failure is logged (`SecureRandom: getrandom failed: <strerror>`) and then thrown as `std::runtime_error("getrandom failed")`. Unit tests are in `src/test/unit/game/`: `secure_random_bytes_fills_buffer.h`, `secure_random_bytes_calls_differ.h`, `secure_random_uniform_index_bounds.h`, `secure_random_retries_on_eintr.h`, `secure_random_throws_on_failure.h`, `secure_random_handles_short_reads.h` and `secure_random_logs_failure.h`. The integration test `src/test/integration/multi_game_no_random_failure.h` starts `bj_multi` with a valid config, quits, and checks that it exits 0 and the game log shows the startup shuffle ran with no `getrandom failed` line.

### SFML fetched by CMake, shell build scripts removed
SFML 3.1.0 is no longer bundled in the repo. With `-DBJ_BUILD_GUI=ON`, CMake `FetchContent` (in `CMakeLists.txt`) downloads it at commit `8835b6b955c96fa1ad1278a8dae6f05c4143effc` (the 3.1.0 tag), builds the graphics, window and system modules as static libraries and links them into `bj_gui`. The `SFML-3.1.0/` folder and the whole `scripts/` folder are removed, so CMake is the only way to build. The `unit_tests` ctest entry now runs from the project root.

### Abort after unreachable asserts in the IPC layer
`ConnectionRegistry::getConnections` (`src/ipc/connection_registry.h`) and `MultiProcessMessageReceiver::getMessage` (`src/engine/multi_process/message/receiver.h`) ended in `assert(false)` with no return. A `Release` build strips the assert, so both fell off the end of a non-void function. The asserts stay, and `std::abort()` now follows each, so every build type stops there. No test was added: the path is unreachable in normal use and the change is small.

### Whole project built as C++17
`CMakeLists.txt` sets `CMAKE_CXX_STANDARD 17` for every target. The separate C++17 setting on `bj_gui` is gone, because the GUI needs C++17 for SFML 3 and nothing in the project is C++11-only. The README, `CLAUDE.md` and `dependencies.md` now say C++17. This is recorded as its own entry because it changes the compiler requirement for every target.

### Logger level order and failed-open behaviour
`includes/bjlogger.h`: levels are now ordered `ERROR`, `WARN`, `INFO`, `DEBUG` and each includes the ones before it, so `--log-level=DEBUG` logs everything. The mask defaults to `ERROR`, so logging before `open()` is defined. The unleveled `LOG(msg)` overload, the two unused `operator<<` overloads and `setMask()` are removed; the four start and exit banner lines in `src/mains/cli_main.cpp` and `src/mains/single_process.cpp` now log at `INFO`. As a result `bj_single`, whose logger is fixed at `ERROR`, no longer writes those two lines to `logs/bj_single_process.log`. `WARN` and `DEBUG` stay although no call site uses them. When no log file is open, only `ERROR` lines are written, to stderr, and nothing goes to stdout; a failed `open()` prints `Failed to open log file <path>; only errors will be logged, to stderr.` Unit tests are in `src/test/unit/logging/`: `log_level_error.h`, `log_level_warn.h`, `log_level_info.h`, `log_level_debug.h`, `log_default_mask.h`, `parse_log_level.h` and `log_without_file_stderr.h`. This closed known issues 25, 26, 27, 28, 30 and 31.

### Retry a failed connection instead of crashing at startup
`UNIXSocketClient::connect` (`src/ipc/unix_socket/client.h`) returns false on failure instead of throwing, and `MultiProcessMessageSender::reconnect` (`src/engine/multi_process/message/sender.h`) retries every 200 ms, where it used to throttle to once every 3 seconds. A process started before its peer is listening now waits and connects when the peer appears. The client's `pump()` and `sendMessage()` are guarded when there is no connection; `sendMessage` logs an ERROR and drops the message. A failed connect is logged at INFO and a failed handshake write at ERROR, once per run of failures. `MessageSender::reconnect()` (`src/engine/message/sender.h`) now returns true only if that call made a connection, and `Subsystem::tick()` (`src/engine/subsystem.h`) calls `onReconnected()` only then, so the CLI queues its restart message once per real connection, not every tick. `MultiProcessMessageSender::isConnected()` returns true for a sender with no client, so Game no longer takes the reconnect branch every tick. In `src/mains/multi_process.cpp` the two fixed `usleep` calls are gone: `bj_multi` removes stale game and player socket files, starts `bj_game`, waits for its socket file (every 10 ms, up to 5 seconds), starts `bj_player`, waits again, then starts `bj_cli`. A child that exits before opening its socket makes `bj_multi` stop the others and exit with 1. This closed known issues 20, 21 and 33. No tests were added yet; the gap is known issue 50. Known issue 49 (messages dropped while a link is down) is new.

### Tests split into unit, component and integration
The separate unit-test and integration-test source folders were merged into `src/test/`. No test logic changed, only paths, the test mains and CMake. There are three test programs, all run from the project root, and `ctest` runs each as its own entry (`unit_tests`, `component_tests`, `integration_tests`). The shared framework is in `src/test/`: the base `Test` class (`test.h`), `game_test.h`, `cli_test.h` and `player_test.h`, `testable_cli.h`, `config_test_util.h`, `process_helpers.h` and the step harness in `src/test/step/`, which sends a message and compares every message the subsystem sends back (count, order, recipient, kind and body).
- `bj_unit_tests` (`src/test/unit/unit_test_main.cpp`, log `logs/unit_test.log`) had 21 tests of single pieces: the secure random source and the shuffles (`unit/game/`), the logger (`unit/logging/`) and the config loader (`unit/config/`); it has 29 now (see "Messages that arrive with the handshake are delivered").
- `bj_component_tests` (`src/test/component/component_test_main.cpp`, log `logs/component_test.log`) has 74 tests. Each drives one whole subsystem (Game, Player or CLI) through its messages with a recording sender, in one process and without sockets. They are in `component/game/`, `component/player/` and `component/cli/`, and the rigged decks are in `component/game/decks/`.
- `bj_integration_tests` (`src/test/integration/integration_test_main.cpp`) had 4 tests that start the real `bj_multi` and its children (`integration/`); it had 8 after the next entry, 9 after "Integration test helpers fixed and a missing-folder test added", and 10 now (see "A peer that never sends its handshake name is disconnected").

### `bj_multi` ends when any child exits, and integration tests for start-up
`src/mains/multi_process.cpp` no longer calls `waitpid` on Game, Player and CLI one after another with no limit. It waits for whichever of the three exits first, gives the other two up to 2 seconds to exit by themselves, then stops any still running with SIGTERM, and SIGKILL if the child has not exited 500 ms later. It prints `<name> did not exit within 2 seconds of the game ending and was stopped.` to stderr for each child it had to stop. The exit code is 0 only if the first child to exit exited with code 0 and none had to be stopped, otherwise 1. If a child fails to spawn, the ones already started are stopped. With `bj_multi`, when the player quits the whole game ends. This closed known issue 23.

Four integration tests in `src/test/integration/`: `player_alone_keeps_running.h` (a process started before its peer keeps running, and the failed connect is logged once across retries), `processes_started_in_wrong_order.h` (a working game with the menu shown once and a clean quit), `multi_quit_right_after_launch.h` (a quit right after launch shuts everything down) and `multi_game_socket_missing_folder.h` (`bj_multi` exits 1 when `bj_game` cannot open its socket). The helper `testutil::Proc` and the functions `KillGroup`, `WaitGroupGone`, `WaitForText` and `CountOccurrences` are in `src/test/process_helpers.h`, and `CMakeLists.txt` passes `BJ_GAME_PATH`, `BJ_PLAYER_PATH` and `BJ_CLI_PATH` to `bj_integration_tests`. `bj_integration_tests` then had 8 tests and took about 2 seconds (10 and about 9 seconds now). The remaining gaps are in known issue 50.

### Messages that arrive with the handshake are delivered
A message read in the same call as the handshake name was never delivered, so a quit typed right after start could leave `bj_multi` hanging. Three causes, all fixed in `src/ipc/connection.h` and `src/ipc/connection_registry.h`. `Connection::appendToBuffer` passed the length as a start position to `std::string::append` and appended nothing; it now takes only the string and appends all of it. `ConnectionRegistry::pump` only looked at a connection when its socket had new bytes; it now calls the new `Connection::deliverBuffered()` on connections without new bytes. `Connection::pump` decoded one frame per call; `deliverBuffered()` decodes every complete frame in the buffer without reading the socket, and `pump()` is a read followed by `deliverBuffered()`. A frame that fails to decode is logged and skipped, and the frames after it are still delivered. A connection can now queue several messages in one tick, where before it queued at most one per call. The per-state message gate is not affected, because `Dispatcher::dispatch` checks each message against the current state and transitions are immediate. This closed known issue 15.

Eight unit tests in `src/test/unit/ipc/`, with the helper `ipc_test_util.h`: `ConnectionDeliversSeededMessage`, `ConnectionDeliversAllFramesInOrder`, `ConnectionHoldsPartialFrame`, `ConnectionSkipsBadFrameAndDeliversNext`, `ConnectionPumpDeliversBufferedThenReadsSocket`, `ConnectionEofDeliversBufferedDataAndMarksClose`, `ConnectionRegistryDeliversSeededMessageWithoutNewBytes` and `ConnectionRegistryMixedSeededAndLiveConnections`. `bj_unit_tests` now has 29 tests. A related case, a peer that sends its name plus a message and closes at once, still loses the message: known issue 51.

### `bj_multi` starts its children from its own folder and ends them with it
`src/mains/multi_process.cpp` used to start `./build/bj_game`, `./build/bj_player` and `./build/bj_cli`, so it only worked from the project root with a `build/` folder. It now reads the folder its own executable is in from `/proc/self/exe` (`OwnFolder()`) and starts the three from there. The flag `--bin-dir=<folder>` overrides it; a relative value is relative to the current directory. An empty value, or an own folder that cannot be read, prints an error and exits 1 before anything starts. Each child also sets `PR_SET_PDEATHSIG` (SIGKILL) before `exec`, and exits at once if `bj_multi` was already gone, so the kernel kills the three if `bj_multi` is killed. This closed the orphaned-children part of known issue 24. There are no tests yet for `--bin-dir` or for the children ending with `bj_multi` (known issue 50).

### Integration test helpers fixed and a missing-folder test added
Fixes from a review of the integration tests, in `src/test/process_helpers.h` and `src/test/integration/`. `Multi` is now a subclass of `Proc`, so the fork and wait code exists once. A started process dies if the test program is killed (`PR_SET_PDEATHSIG`). `~Proc` kills the process group even after the process was waited for. `WaitGroupGone` ignores zombies, through the new `GroupHasLiveMember`. `Wait` returns minus the signal number for a process killed by a signal, and polls every 10 ms. The stdin pipe is close-on-exec. The new `SendLineUntilExit` replaces the hand-written quit loops, and `WaitForFiles` polls every 10 ms.

Test changes: `MultiQuitRightAfterLaunchShutsDownAll` runs its scenario 20 times. `PlayerAloneKeepsRunning` now starts `bj_game` afterwards and requires `Player connected` in the game log, which proves the retry. `ProcessesStartedInWrongOrderStillWork` uses `SendLineUntilExit`. The new `MultiPlayerSocketInMissingFolderStopsGame` (`src/test/integration/multi_player_socket_missing_folder.h`) checks that `bj_multi` stops the game when `bj_player` cannot open its socket. `bj_integration_tests` then had 9 tests and took about 4 seconds (10 and about 9 seconds now).

### Dropped messages logged, a dead loop removed, a destructor made virtual
`Dispatcher::dispatch` (`src/engine/dispatcher.h`) now logs at `WARN` when the current state does not accept a message: `<state machine name>: dropped <message name>[ from <sender>], not accepted in state <state name>`. The ` from <sender>` part is left out when the sender is empty, as it is for a message that did not come over a connection. This is the first call site that uses `WARN`. `bj_single`'s logger is fixed at `ERROR`, so it does not write these lines. The dead second loop in `ConnectionRegistry::pump()` (`src/ipc/connection_registry.h`) is removed, and `ConsoleInputHandler`'s destructor (`src/engine/console/input_handler.h`) is now virtual. No tests were added: the destructor and the loop change no behaviour, and the log line has no test. This closed known issues 32, 36 and 37.

### Outgoing messages are buffered instead of spinning on a full socket
`Connection::sendMessage` (`src/ipc/connection.h`) used to retry a write that returned `EAGAIN`/`EWOULDBLOCK` in a tight loop, so a peer that stopped reading froze the sender at full CPU. `Connection` now has a send buffer. `sendMessage` appends the framed message and calls `flushSendBuffer()`, which writes as much as the socket takes and keeps the rest for later ticks. It never waits. `ConnectionRegistry::pump()` (`src/ipc/connection_registry.h`) and `UNIXSocketClient::pump()` (`src/ipc/unix_socket/client.h`) call `flushSendBuffer()` on every connection each tick. `pendingSendBytes()` reports what is still queued, and `kMaxSendBufferBytes` (1 MiB) is the cap. If a message would take the buffer past the cap, the connection logs ERROR `Connection: <peer> is not reading, send buffer is full, closing the connection`, clears the buffer, marks itself for close and `sendMessage` returns false. A write that fails for any reason other than a full socket logs ERROR `Connection: write to <peer> failed: <reason>, closing the connection` and does the same. The connection closes in both cases because dropping messages and carrying on would leave the peer with a gap in its messages. `sendMessage` on a connection already marked for close returns false. `EINTR` is now retried; it used to count as an error. Limits: the server side removes a marked connection on its next pump, but the client does not check the mark yet, so its later sends are refused (step 1 of "Independently restartable subsystems"). A write to a socket whose peer has closed still raises `SIGPIPE` before the write-error path is reached. A process that exits with bytes still in its send buffer loses them, which needs the socket to be full at the last send. No tests were added; it was checked by hand with a socket pair whose peer never reads (the socket took 93 messages of 1000 bytes, the rest were buffered without waiting, and the connection was marked for close at the cap) and a second run where the peer started reading and every byte arrived. The gap is listed in known issue 50. This closed known issue 7.

### A peer that never sends its handshake name is disconnected
`BlackjackHandshake::evictStalePendingConnections()` (`src/ipc/blackjack_handshake.h`) existed but nothing called it, so a peer that connected and never sent its name held an open socket forever. `BlackjackHandshake::pump()` now calls it first on every call, before the poll, so it also runs on ticks where no socket has anything to read. A peer that has not sent its name within `HANDSHAKE_TIMEOUT_SECONDS` (5, a constant in the same file, not a setting) is disconnected, and the server logs ERROR `Handshake: evicting connection, handshake never completed`. The 5 seconds count from when the connection was accepted, not from the last byte received. Start-up is unaffected, because the game's own processes send their name straight after connecting. The integration test `GameDropsConnectionThatSendsNoName` (`src/test/integration/game_drops_silent_connection.h`, registered in `integration_test_main.cpp`) starts `bj_game` alone, opens a silent connection and one that sends the name `Player`, and checks that the silent one is closed no sooner than 4 seconds and within 8, that the eviction line is logged once, and that the named connection stays open and the game keeps running. It waits out the timeout, so `bj_integration_tests` now has 10 tests and takes about 9 seconds. Removing the call makes this test fail and the other nine pass. This closed known issue 16.

### Binaries built into `bin/`
Every target in `CMakeLists.txt` (`bj_single`, `bj_multi`, `bj_game`, `bj_player`, `bj_cli`, the three test programs and, when built, `bj_gui`) sets `RUNTIME_OUTPUT_DIRECTORY` to `${CMAKE_SOURCE_DIR}/bin`, so the binaries are in `bin/` at the project root. `build/` still holds the object files and the CMake and Ninja files, and is still the folder used in `cmake -S . -B build`, `cmake --build build` and `ctest --test-dir build`. `bin/` is gitignored. Run the programs as `./bin/bj_multi`, `./bin/bj_unit_tests` and so on, from the project root. `bj_multi` finds its children without a change, because it starts them from its own folder. The integration tests get the binary paths from CMake. `bj_gui` was not built or run after this change. Earlier entries that name `./build/bj_*` describe where the binaries were at the time.
