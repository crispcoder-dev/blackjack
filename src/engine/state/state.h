#pragma once

#include "engine/message/message.h"
#include "engine/state/kind.h"
#include <memory>
#include <string>

class State {
public:
  virtual ~State() {}

  /**
   * Returns the kind of the state.
   * Must be supplied by subclasses.
   */
  virtual const StateKind &kind() const = 0;

  /**
   * Returns true if the state can accept the message.
   */
  virtual bool accept(const std::shared_ptr<Message> &msg) {
    return false;
  }

  virtual void onEntry() {
    // do nothing
  }

  virtual void onExit() {
    // do nothing
  }

  /**
   * Returns the state name.
   */
  std::string getName() const {
    return kind().name();
  }

  /**
   * Call for real time update with delta time
   */
  virtual void onTick(double dt) {
    // do nothing
  }
};
