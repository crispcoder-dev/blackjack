#pragma once

#include "engine/interface/phase_kind.h"

namespace engine_phase {
inline const PhaseKind &Start() {
  static const PhaseKind k("engine.phase.start");
  return k;
}
inline const PhaseKind &Waiting() {
  static const PhaseKind k("engine.phase.waiting");
  return k;
}
inline const PhaseKind &Running() {
  static const PhaseKind k("engine.phase.running");
  return k;
}
inline const PhaseKind &Quit() {
  static const PhaseKind k("engine.phase.quit");
  return k;
}
} // namespace engine_phase
