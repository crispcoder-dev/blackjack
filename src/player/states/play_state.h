#pragma once

#include "message.h"
#include "state.h"
#include <memory>
#include <string>

class PlayState : public State {
public:
  PlayState() {}

  std::string getName() const override {
    return "PlayState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "QuitMessage" ||
           name == "RestartMessage" ||
           name == "RoundCompletedMessage" ||
           name == "PlayerWinMessage" ||
           name == "PlayerLoseMessage" ||
           name == "PlayerBustMessage" ||
           name == "PlayerPushMessage" ||
           name == "PlayerSurrenderedMessage" ||
           name == "PlayerBlackjackMessage" ||
           name == "PlayerChoiceMessage" ||
           name == "InsuranceOfferMessage" ||
           name == "InsuranceMessage" ||
           name == "InsuranceResultMessage" ||
           name == "InputMessage" ||
           name == "TableDataMessage";
  }

  void onEntry() override {}
};
