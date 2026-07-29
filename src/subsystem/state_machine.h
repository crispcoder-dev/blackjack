#pragma once

#include "bjlogger.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include <cassert>
#include <map>
#include <memory>
#include <string>

class StateMachine {
public:
  StateMachine() {}

  void setCurrentState(const std::shared_ptr<State> &state) {
    current_state_ = state;
  }

  void transition(StateKind kind) {
    auto it = states_.find(kind);
    assert(it != states_.end() && "StateMachine: attempted to transition to unregistered state");
    transition(it->second);
  }

  const std::shared_ptr<State> &getCurrentState() const {
    return current_state_;
  }

  void registerState(const std::shared_ptr<State> &state) {
    states_[state->kind()] = state;
  }

  std::string getName() const {
    return name_;
  }

  void setName(const std::string &name) {
    name_ = name;
  }

protected:
  void transition(const std::shared_ptr<State> &state) {
    assert(state != nullptr && "StateMachine: attempted to transition to a null state");
    logger.LOG(bjlogger::INFO, name_ + ": state transition to " + state->getName());
    setCurrentState(state);
    state->onEntry();
  }

private:
  std::shared_ptr<State> current_state_;
  std::map<StateKind, std::shared_ptr<State>> states_;
  std::string name_;
};
