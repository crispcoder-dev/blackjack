#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "player/bank.h"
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
                   const std::shared_ptr<WagerControl> &wager_control) {
    sender_ = sender;
    bank_ = bank;
    wager_control_ = wager_control;
  }

  std::string getName() const override {
    return "InsuranceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string input = msg->getBody();
    if (bank_->getBalance() < wager_control_->getWager() / 2) {
      sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", ""));
      sender_->sendMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
      return;
    }

    if (input == "Accepted") {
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
};
