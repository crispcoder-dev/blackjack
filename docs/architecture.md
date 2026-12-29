# Architecture

## Engine

`src/engine/` is blackjack-agnostic plumbing shared by every subsystem:

- **Subsystem** (`engine/subsystem.h`): the per-process tick loop. Each tick: if disconnected, try to reconnect (a failed connect is retried every 200 ms, and `onReconnected()` runs only on the tick that makes a connection), pump the transport (every complete frame already buffered for a connection is delivered on each pump, including when no new bytes arrived), poll local input, drain the message queue (up to 100 messages) through the dispatcher, then run the current state's `onTick`.
- **Dispatcher** (`engine/dispatcher.h`): a map of `MessageKind -> handlers`. Before dispatching, it checks the current state's `accept()` for that message kind; a rejected message is dropped and logged at `WARN` with the message, its sender (if it came over a connection) and the state. `engine_msg::SetInterfacePhase` bypasses this gate on purpose so the interface can always be told to change phase.
- **StateMachine** (`engine/state_machine.h`): holds states by `StateKind`, transitions by calling `onEntry()` on the new state.
- **MessageQueue** (`engine/message/queue.h`): plain FIFO, capped at 1000 messages; past the cap it logs and drops instead of growing.
- **Message** (`engine/message/message.h`): kind, sender, recipient, and a single string body. There's no shared schema — each subsystem defines and parses its own body format (usually `|`-delimited fields, see `game/message/messages/to_player/hand_outcome.h`).

`MessageKind` (`engine/message/kind.h`) is a string-literal wrapper, so each subsystem can declare its own message kinds without a central enum.

## Subsystems

Each runs as its own process (or, in single-process mode, its own object in one process) with its own state machine, dispatcher, and handlers:

- **Game** (`src/game/`): owns the `Table` (seats, hands, dealer hand), `Deck`, and `RuleBook`. State machine: `Start -> Insurance`/`Wager -> Deal -> PlayerTurn -> DealerTurn -> Showdown -> Start`.
- **Player** (`src/player/`): owns a `Bank` (balance) and `WagerControl` (current wager). Translates interface requests (cash in, change wager, choice) into game-bound messages, and game outcomes into balance changes.
- **CLI** (`src/cli/`): console interface, talks only to Player.
- **GUI** (`src/gui/`, in progress): SFML-based; draws the table and seats but isn't wired into the message flow yet.

## IPC (multi-process mode)

`src/ipc/`:

- **Transport**: Unix domain sockets (`ipc/unix_socket/client.h`, `server.h`). Each subsystem has a server socket that the next subsystem downstream connects to as a client (CLI connects to Player, Player connects to Game).
- **Framing** (`ipc/message/framer.h`): 4-byte big-endian length prefix in front of each payload.
- **Codec** (`ipc/message/codec.h`): payload is `[1-byte kind-name length][kind name][1-byte recipient length][recipient][body]`.
- **Handshake** (`ipc/blackjack_handshake.h`): a newly accepted connection has 5 seconds to send its name and is disconnected if it has not (checked on every tick); only `"Player"`, `"Game"`, `"Interface"` are accepted, anything else is closed. Entirely non-blocking — accepting and handshaking are both polled, so one slow or silent peer can't stall any other connection.
- **ConnectionRegistry** (`ipc/connection_registry.h`): maps peer name to its connections, polled every tick with `poll()`. A connection with new bytes reads them and then delivers every complete buffered frame; one without new bytes still delivers what is already buffered, such as a message that arrived together with the handshake name. A frame that fails to decode is logged and skipped.
- **Sending** (`ipc/connection.h`): `Connection::sendMessage` appends the framed message to a send buffer and writes what the socket will take; it never waits. `ConnectionRegistry::pump()` and `UNIXSocketClient::pump()` flush each connection's buffer every tick, so the rest of a message goes out on later ticks. The buffer is capped at 1 MiB (`kMaxSendBufferBytes`). Past the cap, or on a write error other than a full socket, the connection logs ERROR, drops its buffer, marks itself for close and `sendMessage` returns false; the connection closes rather than drop messages and leave the peer with a gap. The server side removes a marked connection on its next pump. The client does not check the mark yet (see `known-issues.md`).
- **Start-up order**: `bj_multi` starts the three programs from the folder its own executable is in (or `--bin-dir`). It removes any stale game and player socket files, starts `bj_game`, waits for its socket file to appear (polling every 10 ms, up to 5 seconds), then does the same for `bj_player`, then starts `bj_cli`. If a child exits before opening its socket, `bj_multi` prints which one, stops any child already started and exits with code 1. If the file has not appeared after 5 seconds it prints a warning and starts the next process anyway. A process started by hand before its peer is listening does not crash: `UNIXSocketClient::connect` returns false and the sender retries every 200 ms.
- **Shutdown**: `bj_multi` is the single-player launcher, so the game ends when any one of the three processes does. It waits for whichever of `bj_game`, `bj_player` and `bj_cli` exits first and gives the other two up to 2 seconds to exit by themselves, which is the normal case after a quit. It then stops any still running with SIGTERM, and with SIGKILL if that child has not exited 500 ms later, and prints `<name> did not exit within 2 seconds of the game ending and was stopped.` to stderr for each. The exit code is 0 only if the first child to exit did so with code 0 and none had to be stopped; otherwise it is 1. If a child fails to spawn, the ones already started are stopped. Each child also asks the kernel to kill it if `bj_multi` itself is killed.
- **Messages while a link is down**: `UNIXSocketClient::sendMessage` logs an ERROR (`<name>: not connected, dropping <message>`) and drops the message. Nothing queues it for later (see `known-issues.md`).

## Single-process mode

`SingleProcessMessageSender` (`engine/single_process/message/sender.h`) plus a bare `MessageQueue` per subsystem replace the socket client/server pair: `sendMessage` looks up the recipient's queue and calls `receiveMessage` directly, no framing or encoding involved. `Game`, `Player`, and `CLI` are identical in both modes — only the sender/receiver wiring in `src/mains/single_process.cpp` vs. the per-subsystem `src/mains/{game,player,cli}_main.cpp` differs.

## Shuffling

`SecureRandom` (`src/game/secure_random.h`) reads bytes from the Linux kernel's CSPRNG with `getrandom` and applies rejection sampling to produce an unbiased `uniformIndex`, used to drive a standard Fisher-Yates shuffle (`Deck::shuffleFisherYatesCSPRNG`).

`SecureRandom::randomBytes` takes an optional source function (the `SecureRandom::RandomSource` typedef, which has the signature of `getrandom`; the default is `::getrandom`), so tests can substitute a fake. It retries on `EINTR` and on short reads. Any other failure is logged (`SecureRandom: getrandom failed: <strerror>`) and then thrown as `std::runtime_error("getrandom failed")`.

## Logging

`bjlogger::Logger` (`includes/bjlogger.h`) is a thin wrapper over an `ofstream`: one log file per process, filtered by a level mask set at startup. The levels are ordered `ERROR`, `WARN`, `INFO`, `DEBUG`, and each includes the ones before it, so a mask of `DEBUG` logs everything. Each line is prefixed with its level and flushed on every call rather than buffered. The mask defaults to `ERROR`, so logging before `open()` is defined. If no file is open (`open()` was not called, or it failed), only `ERROR` lines are written, to stderr; nothing is ever written to stdout, which the console interface uses. A failed `open()` prints one line to stderr saying so.

## Config

Defaults live in `src/config/config.h`, as constants that each main falls back to when a flag isn't given. `blackjack-config.json` is read only by `bj_multi` (`src/mains/multi_process.cpp`, through `LoadLauncherConfig` in `src/config/launcher_config.h`), which stops with an error if the file or any field is missing and otherwise forwards the values to the `bj_game`/`bj_player`/`bj_cli` children as `--log-level`/`--log-path`/`--socket-path` arguments. Running those binaries directly (not through `bj_multi`) skips the config file entirely and falls back to the hardcoded defaults.
