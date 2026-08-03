#pragma once

#include "engine/state/kinds.h"
#include "engine/state/state.h"

class QuitState : public State {
public:
  QuitState() {}

  const StateKind &kind() const override {
    return engine_state::Quit;
  }

  void onEntry() override {
    // do nothing
  }
};
