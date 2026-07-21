#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <string>

class WaitState : public State {
public:
  WaitState() {}

  std::string getName() const override {
    return "WaitState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "ChangeWagerResponseMessage" ||
           name == "CashInResponseMessage" || name == "PlayResponseMessage" ||
           name == "InputResponseMessage";
  }

  void onEntry() override {}
};
