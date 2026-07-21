#pragma once

#include "bjlogger.h"
#include "state.h"
#include <string>

class QuitState : public State {
public:
  QuitState() {}

  std::string getName() const override {
    return "QuitState";
  }

  void onEntry() override {
    logger.LOG(bjlogger::INFO, "Entering quit state..");
  }
};
