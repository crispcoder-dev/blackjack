#pragma once

#include "engine/state/kind.h"

namespace cli_state {
constexpr StateKind Start{ "cli.start" };
constexpr StateKind Quit{ "cli.quit" };
constexpr StateKind Wait{ "cli.wait" };
constexpr StateKind Play{ "cli.play" };
} // namespace cli_state
