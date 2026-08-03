#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "interface/phase_kinds.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/display_balance.h"
#include "utils/utils.h"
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
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<Bank> bank_;
};
