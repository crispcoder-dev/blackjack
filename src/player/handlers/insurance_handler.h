#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_game/insurance_response_message.h"
#include "player/messages/to_interface/insufficient_funds_message.h"
#include "player/messages/to_interface/request_insurance_message.h"
#include "player/wager_control.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class InsuranceHandler : public MessageHandler {
public:
  InsuranceHandler(const std::shared_ptr<MessageSender> &sender,
                   const std::shared_ptr<StateMachine> &state_machine,
                   const std::shared_ptr<Bank> &bank,
                   const std::shared_ptr<WagerControl> &wager_control) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
    wager_control_ = wager_control;
  }

  std::string getName() const override {
    return "InsuranceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string input = msg->getBody();
    if (bank_->getBalance() >= wager_control_->getWager() / 2) {
      if (input == "Accepted") {
        message_sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
      } else if (input == "Rejected") {
        message_sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
      } else {
        logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
        message_sender_->sendMessage(std::make_shared<RequestInsuranceMessage>("Interface", ""));
      }
    } else {
      message_sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Insufficient funds to place insurance bet."));
      message_sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
