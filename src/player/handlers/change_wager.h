#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/change_wager_response.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/wager_control.h"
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
    if (!utils::is_integer(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, getName() + ": bad integer.");
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    int wager = std::stoi(msg->getBody());
    if (wager < 0) {
      logger.LOG(bjlogger::ERROR, getName() + ": wager less than 0");
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    if (bank_->getBalance() < wager) {
      message_sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
      message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Rejected"));
      message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    wager_control_->setWager(wager);
    message_sender_->sendMessage(std::make_shared<ChangeWagerResponseMessage>("Interface", "Accepted"));
    message_sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
