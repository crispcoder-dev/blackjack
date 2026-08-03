#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/cash_in_response.h"
#include "utils/utils.h"
#include <memory>
#include <string>

class CashInHandler : public MessageHandler {
public:
  CashInHandler(const std::shared_ptr<MessageSender> &sender,
                const std::shared_ptr<StateMachine> &state_machine,
                const std::shared_ptr<Bank> &bank)
      : sender_(sender),
        state_machine_(state_machine),
        bank_(bank) {}

  std::string getName() const override {
    return "CashInHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!utils::is_integer(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, getName() + ": bad cash in message");
      sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    int amount = std::stoi(msg->getBody());
    if (amount < 1) {
      logger.LOG(bjlogger::ERROR, getName() + ": cash in amount less than 1");
      sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    bank_->add(amount);
    sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Accepted"));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
