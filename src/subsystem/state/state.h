#pragma once

#include "subsystem/message/message.h"
#include "subsystem/state/state_kind.h"
#include <memory>
#include <string>

class State {
public:
  virtual ~State() {}

  virtual bool accept(const std::shared_ptr<Message> &msg) {
    return false;
  }

  virtual void onEntry() = 0;

  virtual StateKind kind() const = 0;

  std::string getName() const {
    return stateKindToString(kind());
  }

private:
  std::string name_;
};
