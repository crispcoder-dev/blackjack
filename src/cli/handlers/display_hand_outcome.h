#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "player/message/messages/to_interface/display_hand_outcome.h"
#include <iostream>
#include <memory>
#include <string>

class DisplayHandOutcomeHandler : public MessageHandler {
public:
  DisplayHandOutcomeHandler() {}

  std::string getName() const override {
    return "DisplayHandOutcomeHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    DisplayHandOutcomeMessage outcome_msg(msg->getRecipient(), msg->getBody());
    const std::string &outcome = outcome_msg.outcome();

    if (outcome == "Blackjack") {
      std::cout << "Blackjack! You win " << outcome_msg.payout() << ".\n";
    } else if (outcome == "Win") {
      std::cout << "You win " << outcome_msg.payout() << ".\n";
    } else if (outcome == "Bust") {
      std::cout << "Bust! You lose.\n";
    } else if (outcome == "Lose") {
      std::cout << "You lose.\n";
    } else if (outcome == "Push") {
      std::cout << "Push. Wager returned.\n";
    } else if (outcome == "Surrender") {
      std::cout << "Surrendered. Half wager returned.\n";
    } else {
      std::cout << "Outcome: " << outcome << "\n";
    }
    std::cout << "Balance is " << outcome_msg.balance() << "\n";
  }
};
