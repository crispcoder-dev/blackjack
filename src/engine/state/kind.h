#pragma once

#include "engine/core/kind.h"

class StateKind : public Kind {
public:
  // Pulls kind constructor into this namespace
  using Kind::Kind;
};
