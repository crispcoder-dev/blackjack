#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/display_hand_result.h"
#include "utils/utils.h"
#include <memory>
#include <string>

class PlayerSurrenderHandler : public MessageHandler {
public:
  PlayerSurrenderHandler(const std::shared_ptr<MessageSender> &sender,
                         const std::shared_ptr<StateMachine> &state_machine,
                         const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "PlayerSurrenderHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    int winnings = 0;
    if (utils::is_integer(msg->getBody())) {
      winnings = std::stoi(msg->getBody());
    } else {
      logger.LOG(bjlogger::ERROR, getName() + ": bad integer.");
      winnings = 0;
    }
    bank_->add(winnings);
    std::string balance = std::to_string(bank_->getBalance());
    std::string display_message = "Player Surrendered\n";
    display_message += "Balance is " + balance + "\n";
    message_sender_->sendMessage(std::make_shared<DisplayHandResultMessage>("Interface", display_message));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
