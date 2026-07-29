#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_interface/display_hand_result_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include "utils/utils.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

class HandResultHandler : public MessageHandler {
public:
  HandResultHandler(const std::shared_ptr<MessageSender> &sender,
                    const std::shared_ptr<StateMachine> &state_machine,
                    const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "HandResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string result = "";
    std::string winnings_str = "";
    int winnings = 0;
    std::stringstream ss;
    ss << msg->getBody();
    std::getline(ss, winnings_str);
    if (Utils::isInteger(winnings_str)) {
      winnings = std::stoi(winnings_str);
    } else {
      logger.LOG(bjlogger::ERROR, "Player::HandResultHandler: bad integer.");
      winnings = 0;
    }
    std::getline(ss, result);
    ss.clear();
    ss.str("");
    std::string display_message;

    if (result == "Bust") {
      display_message = "Player Bust";
    } else if (result == "Push") {
      bank_->add(winnings);
      ss << "Player Push, returned wager " << winnings;
      display_message = ss.str();
    } else if (result == "Blackjack") {
      bank_->add(winnings);
      ss << "Player has Blackjack! Won " << winnings << "!";
      display_message = ss.str();
    } else if (result == "Win") {
      bank_->add(winnings);
      ss << "Player Wins! Won " << winnings << "!";
      display_message = ss.str();
    } else if (result == "Lose") {
      display_message = "Player Loses";
    } else if (result == "Surrendered") {
      bank_->add(winnings);
      display_message = "Player Surrendered";
    }

    ss.clear();
    ss.str("");
    std::string balance = std::to_string(bank_->getBalance());
    ss << display_message << "\n";
    ss << "Balance is " + balance << "\n";
    display_message = ss.str();

    message_sender_->sendMessage(std::make_shared<DisplayHandResultMessage>("CLI", display_message));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
