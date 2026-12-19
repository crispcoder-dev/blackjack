# Features

## Working

- Standard blackjack rules: deal, hit, stand, double down, split (including splitting a hand more than once), surrender, insurance, naturals (blackjack), push, bust.
- Dealer draws to 17, keeps one card face down until the round resolves.
- A player has a cash balance: cash in more, change the wager between rounds, see the balance update after every hand.
- The main menu is numbered. Pick a command by its number, by the letter shown in brackets, or by typing its name. Changing the wager takes the amount on the same line, for example `3 100`.
- Command-line interface: play a full round from the terminal, see every hand at the table including the dealer's.
- Two ways to run the game: as a single process, or as three separate processes (game, player, CLI) talking over Unix sockets, to exercise the client/server split.
- Deck reshuffles automatically (using a cryptographically secure shuffle) once the shoe runs low.
- Unit tests for the game rules, the player's bank/wager logic, and the CLI.

## In progress

- Graphical interface (SFML): the table and seats are drawn, but it isn't connected to the game yet — you can't actually play through it.
- Players joining or leaving a seat while the game is already running.

## Not started

See `roadmap.md` for what's planned next.
