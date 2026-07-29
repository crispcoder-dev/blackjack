#pragma once

#include "player/bank.h"
#include "player/messages/to_interface/display_balance_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class CheckBalanceHandler : public MessageHandler {
public:
  CheckBalanceHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<StateMachine> &state_machine,
                      const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "CheckBalanceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<DisplayBalanceMessage>("CLI", std::to_string(bank_->getBalance())));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
