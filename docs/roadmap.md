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

## Take the amount as an argument to `change wager`
Typing `change wager` currently opens a second prompt that asks for the amount (`ChangeWagerConsoleInputHandler`, `src/cli/handlers/console/change_wager.h`, installed from `src/cli/handlers/console/menu.h`). Change the command to take the number on the same line, e.g. `change wager 100`, and drop the second prompt. The same handler has a bug to fix along the way: an out-of-range amount prints "Invalid amount" but is still sent to Player, because the range check doesn't return.
