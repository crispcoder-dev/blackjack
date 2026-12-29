# Features

What the game can do today.

- Standard blackjack rules: deal, hit, stand, double down, split (including splitting a hand more than once), surrender, insurance, naturals (blackjack), push, bust.
- Dealer draws to 17 and stands on all 17s, including soft 17 (an ace counted as 11), and keeps one card face down until the round resolves.
- Surrender is offered when the dealer shows an ace or a ten-value card and does not have blackjack, including after insurance is taken or declined.
- A player has a cash balance: cash in more, change the wager between rounds, see the balance update after every hand.
- Menus and prompts are numbered. Pick a menu command, a move in a round or an insurance answer by its number, by the letter shown in brackets, or by typing its name. Cashing in and changing the wager take the amount on the same line, for example `3 100`.
- A line typed while the game is working is ignored, so a move can't be queued up by accident.
- Command-line interface: play a full round from the terminal, see every hand at the table including the dealer's.
- Two ways to run the game: as a single process, or as three separate processes (game, player, CLI) talking over Unix sockets, to exercise the client/server split.
- The three programs of the multi-process mode can be started by hand in any order. A program started before the one it connects to waits and connects when that one appears, instead of stopping with an error. A command typed before the link is up can still be lost.
- When the multi-process game ends, the launcher always returns to the terminal. Quitting ends all three programs. If one has not stopped 2 seconds after the others, the launcher stops it, says which one, and reports a failure.
- Quitting right after starting the multi-process game no longer hangs it. A command that arrives as a program connects is now handled.
- The multi-process launcher starts the game programs from the folder it is in, so it works from any folder and any build folder, or from another folder you name. If the launcher is killed, the three game programs are stopped too.
- Deck reshuffles automatically (using a cryptographically secure shuffle) once the shoe runs low.
- The log detail setting does what its name says: the most detailed setting records everything, and each setting includes the ones below it. If a log file can't be opened, the game still runs and only errors are reported.
- Automated tests at three levels: small checks of single pieces (shuffle, logging, settings), tests that play through the game, player and command-line parts one at a time, and tests that start the real programs together.

Work in progress and planned features are in `roadmap.md`.
