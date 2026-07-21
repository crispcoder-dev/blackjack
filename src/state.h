#pragma once

#include "message.h"
#include <memory>
#include <string>

class State {
public:
  virtual ~State() {}
  virtual bool accept(const std::shared_ptr<Message> &msg) {
    return false;
  }
  virtual void onEntry() = 0;
  virtual std::string getName() const = 0;

private:
  std::string name_;
};
