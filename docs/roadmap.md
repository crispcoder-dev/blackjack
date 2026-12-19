# Roadmap

## Wire the GUI to the game
The SFML table and seats are drawn but send and receive no messages yet. Needs the same message wiring the CLI already has to Player.

## Let players join and leave seats live
Seats are currently fixed when the game process starts. Players should be able to connect and disconnect while the game keeps running.

## Multi-deck shoe (up to 8 decks)
`Deck` only has `SingleDeck` (52 cards) and `DoubleDeck` (104 cards) today. `design/requirements.txt` calls for a shoe of up to 8 decks.

## Multihand and multiplayer tables
`Table`'s data model already supports multiple seats and multiple hands per seat, but nothing yet lets one player occupy more than one seat, or seats more than one distinct player at a time.

Intended design: multiplayer (more than one distinct player seated at a table at once) and multihand (up to 5 hands per player at a table), with splitting allowed up to 3 times per hand (i.e. up to 4 resulting hands from one original hand).

## Shared bank/ledger subsystem
Move the player balance out of each `Player` process and into a subsystem that can track balances for multiple players across sessions, instead of each player process holding its own in-memory balance.

## Independently restartable subsystems
Each subsystem (game, player, CLI) should be able to be shut down and restarted on its own, without taking the others down, per `design/implementation_notes.txt`.

## Config-driven game parameters and outcome logging
Move hardcoded values (minimum/maximum bet in `rule_book.h`/`wager.h`, starting balance and wager in `player.h`) into config, and add a way to record win/loss outcomes per round, per the "Additions" section of `design/requirements.txt`.

## Completed

### Numbered main menu and `change wager <amount>`
The main menu lists its commands with numbers. A command is selected by its number, by the letter shown in brackets (`p`, `c`, `w`, `b`, `q`, `h`) or by its full name. `change wager` takes the amount on the same line (`3 100`, `w 100` or `change wager 100`) and no longer opens a second prompt. A missing, non-numeric or out-of-range amount is rejected with a message and nothing is sent to Player; before, an out-of-range amount was reported and then sent anyway. Lives in `MenuConsoleInputHandler` (`src/cli/handlers/console/menu.h`); the old second-prompt handler `src/cli/handlers/console/change_wager.h` is removed. Tests are in `src/unit_test/cli/tests/` (`change_wager*.h`, `menu_*.h`, `help.h`).
