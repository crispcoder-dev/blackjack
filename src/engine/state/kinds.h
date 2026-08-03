#pragma once

#include "engine/state/kind.h"

namespace engine_state {
constexpr StateKind Null{ "engine.null" };
constexpr StateKind Start{ "engine.start" };
constexpr StateKind Quit{ "engine.quit" };
constexpr StateKind Wait{ "engine.wait" };
} // namespace engine_state
