#pragma once

#include "engine/state/kind.h"

namespace game_state {
constexpr StateKind Deal{ "game.deal" };
constexpr StateKind DealerTurn{ "game.dealer_turn" };
constexpr StateKind Insurance{ "game.insurance" };
constexpr StateKind PlayerTurn{ "game.player_turn" };
constexpr StateKind Showdown{ "game.showdown" };
constexpr StateKind Start{ "game.start" };
constexpr StateKind Wager{ "game.wager" };
} // namespace game_state
