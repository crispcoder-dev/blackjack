#pragma once

#include "engine/message/kind.h"

namespace engine_msg {
constexpr MessageKind Null{ "engine.null" };
constexpr MessageKind Quit{ "engine.quit" };
constexpr MessageKind Restart{ "engine.restart" };
constexpr MessageKind SetInterfacePhase{ "engine.set_interface_phase" };
} // namespace engine_msg
