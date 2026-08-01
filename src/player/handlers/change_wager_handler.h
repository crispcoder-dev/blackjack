#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_interface/change_wager_response_message.h"
#include "player/messages/to_interface/insufficient_funds_message.h"
#include "player/wager_control.h"
#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include "subsystem/state_machine.h"
#include "utils/utils.h"
#include <memory>
#include <string>

class ChangeWagerHandler : public MessageHandler {
public:
  ChangeWagerHandler(const std::shared_ptr<MessageSender> &sender,
                     const std::shared_ptr<StateMachine> &state_machine,
                     const std::shared_ptr<Bank> &bank,
                     const std::shared_ptr<WagerControl> &wager_control) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
    wager_control_ = wager_control;
  }

  std::string getName() const override {
    return "ChangeWagerHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!Utils::isInteger(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, getName() + ": bad integer.");
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    int wager = std::stoi(msg->getBody());
    if (wager < 0) {
      logger.LOG(bjlogger::ERROR, getName() + ": wager less than 0");
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    if (bank_->getBalance() < wager) {
      message_sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    wager_control_->setWager(wager);
    message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Accepted"));
    message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
