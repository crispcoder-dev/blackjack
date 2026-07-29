#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_interface/display_hand_result_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include "utils/utils.h"
#include <memory>
#include <string>

class PlayerBlackjackHandler : public MessageHandler {
public:
  PlayerBlackjackHandler(const std::shared_ptr<MessageSender> &sender,
                         const std::shared_ptr<StateMachine> &state_machine,
                         const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "PlayerBlackjackHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    int winnings = 0;
    if (!Utils::isInteger(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, "Player::PlayerBlackjackHandler: bad integer.");
      return;
    }

    winnings = std::stoi(msg->getBody());
    bank_->add(winnings);
    std::string balance = std::to_string(bank_->getBalance());
    std::string display_message = "Player has Blackjack! Won " + std::to_string(winnings) + "!\n";
    display_message += "Balance is " + balance + "\n";
    message_sender_->sendMessage(std::make_shared<DisplayHandResultMessage>("CLI", display_message));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
