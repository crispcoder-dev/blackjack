#pragma once

#include "player/bank.h"
#include "player/messages/to_interface/display_balance_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include <memory>
#include <string>

class CheckBalanceHandler : public MessageHandler {
public:
  CheckBalanceHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<Bank> &bank)
      : sender_(sender),
        bank_(bank) {}

  std::string getName() const override {
    return "CheckBalanceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    sender_->sendMessage(std::make_shared<DisplayBalanceMessage>("Interface", std::to_string(bank_->getBalance())));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<Bank> bank_;
};
