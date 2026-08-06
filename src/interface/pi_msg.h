#pragma once

#include "engine/message/kind.h"
namespace pi_msg {
// From player to interface
constexpr MessageKind CashInResponse{ "pi.cash_in_response" };
constexpr MessageKind ChangeWagerResponse{ "pi.change_wager_response" };
constexpr MessageKind DisplayBalance{ "pi.display_balance" };
constexpr MessageKind DisplayHandOutcome{ "pi.display_hand_outcome" };
constexpr MessageKind DisplayInsuranceResult{ "pi.display_insurance_result" };
constexpr MessageKind DisplayTable{ "pi.display_table" };
constexpr MessageKind InsufficientFunds{ "pi.insufficient_funds" };
constexpr MessageKind PlayResponse{ "pi.play_response" };
constexpr MessageKind RequestChoice{ "pi.request_choice" };
constexpr MessageKind RequestInsurance{ "pi.request_insurance" };
constexpr MessageKind RoundCompleted{ "pi.round_completed" };

// From interface to player
constexpr MessageKind CashIn{ "pi.cash_in" };
constexpr MessageKind ChangeWager{ "pi.change_wager" };
constexpr MessageKind CheckBalance{ "pi.check_balance" };
constexpr MessageKind Choice{ "pi.choice" };
constexpr MessageKind Insurance{ "pi.insurance" };
constexpr MessageKind Play{ "pi.play" };
} // namespace pi_msg
