#pragma once

#include "engine/interface/phase_kind.h"

namespace bj_phase {
constexpr PhaseKind Menu{ "blackjack.phase.menu" };
constexpr PhaseKind Wait{ "blackjack.phase.wait" };
constexpr PhaseKind Play{ "blackjack.phase.play" };
constexpr PhaseKind Quit{ "blackjack.phase.quit" };
} // namespace bj_phase
