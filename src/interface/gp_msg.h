#pragma once

#include "engine/message/kind.h"

namespace gp_msg {
constexpr MessageKind Blackjack{ "gp.blackjack" };
constexpr MessageKind Bust{ "gp.bust" };
constexpr MessageKind Choice{ "gp.choice" };
constexpr MessageKind HandOutcome{ "gp.hand_outcome" };
constexpr MessageKind InsuranceOffer{ "gp.insurance_offer" };
constexpr MessageKind InsuranceResult{ "gp.insurance_result" };
constexpr MessageKind Lose{ "gp.lose" };
constexpr MessageKind Push{ "gp.push" };
constexpr MessageKind RoundCompleted{ "gp.round_completed" };
constexpr MessageKind GameSurrender{ "gp.game_surrender" };
constexpr MessageKind TableData{ "gp.table_data" };
constexpr MessageKind WagerResponse{ "gp.wager_response" };
constexpr MessageKind Win{ "gp.win" };
constexpr MessageKind DoubleDown{ "gp.double_down" };
constexpr MessageKind Hit{ "gp.hit" };
constexpr MessageKind InsuranceResponse{ "gp.insurance_response" };
constexpr MessageKind Split{ "gp.split" };
constexpr MessageKind Stand{ "gp.stand" };
constexpr MessageKind PlayerSurrender{ "gp.player_surrender" };
constexpr MessageKind Wager{ "gp.wager" };
} // namespace gp_msg
