#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_interface/cash_in_response_message.h"
#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include "subsystem/state_machine.h"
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
    if (!Utils::isInteger(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, getName() + ": bad cash in message");
      sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    int amount = std::stoi(msg->getBody());
    if (amount < 1) {
      logger.LOG(bjlogger::ERROR, getName() + ": cash in amount less than 1");
      sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    bank_->add(amount);
    sender_->sendMessage(std::make_shared<CashInResponseMessage>("Interface", "Accepted"));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
