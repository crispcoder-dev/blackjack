#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_interface/display_insurance_result_message.h"
#include "player/wager_control.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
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
      bank_->add(wager_control_->getWager());
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("CLI", "Win"));
    } else if (msg->getBody() == "Lose") {
      bank_->withdraw(wager_control_->getWager() / 2);
      message_sender_->sendMessage(std::make_shared<DisplayInsuranceResultMessage>("CLI", "Lose"));
    } else {
      logger.LOG(bjlogger::ERROR, "Player::InsuranceResultHandler: received bad message.");
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
