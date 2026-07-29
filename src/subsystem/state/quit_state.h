#pragma once

#include "bjlogger.h"
#include "state.h"
#include "state_kind.h"
#include <string>

class QuitState : public State {
public:
  QuitState() {}

  StateKind kind() const override {
    return StateKind::Quit;
  }

  void onEntry() override {
    logger.LOG(bjlogger::INFO, "Entering quit state..");
  }
};
