#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "player/bank.h"
#include "player/insurance_bet.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include <memory>
#include <string>

class InsuranceResultHandler : public MessageHandler {
public:
  InsuranceResultHandler(const std::shared_ptr<MessageSender> &sender,
                         const std::shared_ptr<StateMachine> &state_machine,
                         const std::shared_ptr<Bank> &bank,
                         const std::shared_ptr<InsuranceBet> &insurance_bet) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
    insurance_bet_ = insurance_bet;
  }

  std::string getName() const override {
    return "InsuranceResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!insurance_bet_->isPlaced()) {
      logger.LOG(bjlogger::ERROR, getName() + ": received an insurance result but no insurance bet was placed.");
      return;
    }

    size_t stake = insurance_bet_->getStake();
    if (msg->getBody() == "Win") {
      // A win pays 2 to 1 on the stake. The stake itself was never taken from the bank.
      bank_->add(2 * stake);
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Win"));
    } else if (msg->getBody() == "Lose") {
      if (!bank_->withdraw(stake)) {
        logger.LOG(bjlogger::ERROR, getName() + ": balance does not cover the lost insurance bet.");
      }
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Lose"));
    } else {
      logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
      return;
    }
    insurance_bet_->clear();
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<InsuranceBet> insurance_bet_;
};
