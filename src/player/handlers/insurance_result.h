#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/display_insurance_result.h"
#include "player/wager_control.h"
#include <memory>
#include <string>

class InsuranceResultHandler : public MessageHandler {
public:
  InsuranceResultHandler(const std::shared_ptr<MessageSender> &sender,
                         const std::shared_ptr<StateMachine> &state_machine,
                         const std::shared_ptr<Bank> &bank,
                         const std::shared_ptr<WagerControl> &wager_control) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
    wager_control_ = wager_control;
  }

  std::string getName() const override {
    return "InsuranceResultHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Win") {
      // The stake is half the wager rounded down, and a win pays 2 to 1 on it.
      bank_->add(2 * (wager_control_->getWager() / 2));
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Win"));
    } else if (msg->getBody() == "Lose") {
      if (!bank_->withdraw(wager_control_->getWager() / 2)) {
        logger.LOG(bjlogger::ERROR, getName() + ": balance does not cover the lost insurance bet.");
      }
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("Interface", "Lose"));
    } else {
      logger.LOG(bjlogger::ERROR, getName() + ": received bad message.");
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
