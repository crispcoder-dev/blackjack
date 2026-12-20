# Features

## Working

- Standard blackjack rules: deal, hit, stand, double down, split (including splitting a hand more than once), surrender, insurance, naturals (blackjack), push, bust.
- Dealer draws to 17 and stands on all 17s, including soft 17 (an ace counted as 11), and keeps one card face down until the round resolves.
- Surrender is offered when the dealer shows an ace or a ten-value card and does not have blackjack, including after insurance is taken or declined.
- A player has a cash balance: cash in more, change the wager between rounds, see the balance update after every hand.
- Menus and prompts are numbered. Pick a menu command, a move in a round or an insurance answer by its number, by the letter shown in brackets, or by typing its name. Cashing in and changing the wager take the amount on the same line, for example `3 100`.
- A line typed while the game is working is ignored, so a move can't be queued up by accident.
- Command-line interface: play a full round from the terminal, see every hand at the table including the dealer's.
- Two ways to run the game: as a single process, or as three separate processes (game, player, CLI) talking over Unix sockets, to exercise the client/server split.
- Deck reshuffles automatically (using a cryptographically secure shuffle) once the shoe runs low.
- Unit tests for the game rules, the player's bank/wager logic, and the CLI.

## In progress

- Graphical interface (SFML): the table and seats are drawn, but it isn't connected to the game yet — you can't actually play through it.
- Players joining or leaving a seat while the game is already running.

## Not started

See `roadmap.md` for what's planned next.
