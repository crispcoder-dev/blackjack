#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <string>

class PlayerStartState : public State {
public:
  PlayerStartState() {}

  std::string getName() const override {
    return "PlayerStartState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "PlayHandMessage" ||
           name == "CashInMessage" ||
           name == "ChangeWagerMessage" ||
           name == "CheckBalanceMessage" ||
           name == "QuitMessage" ||
           name == "RestartMessage" ||
           name == "WagerResponseMessage";
  }

  void onEntry() override {}
};
