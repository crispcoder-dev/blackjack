#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "player/bank.h"
#include "player/insurance_bet.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/message/messages/to_interface/request_insurance.h"
#include "player/wager_control.h"
#include <memory>
#include <string>

class InsuranceHandler : public MessageHandler {
public:
  InsuranceHandler(const std::shared_ptr<MessageSender> &sender,
                   const std::shared_ptr<Bank> &bank,
                   const std::shared_ptr<WagerControl> &wager_control,
                   const std::shared_ptr<InsuranceBet> &insurance_bet) {
    sender_ = sender;
    bank_ = bank;
    wager_control_ = wager_control;
    insurance_bet_ = insurance_bet;
  }

  std::string getName() const override {
    return "InsuranceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string input = msg->getBody();
    insurance_bet_->clear();

    if (input == "Accepted") {
      size_t stake = InsuranceBet::stakeFor(wager_control_->getWager());
      if (bank_->getBalance() < stake) {
        sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash for insurance."));
        sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
        return;
      }
      insurance_bet_->place(stake);
      sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
      return;
    }

    if (input == "Rejected") {
      sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
      return;
    }

    logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
    sender_->sendMessage(std::make_shared<RequestInsuranceMessage>("Interface", ""));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<InsuranceBet> insurance_bet_;
};
