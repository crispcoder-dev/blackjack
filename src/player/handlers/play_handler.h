#pragma once

#include "player/bank.h"
#include "player/messages/to_game/wager_message.h"
#include "player/messages/to_interface/insufficient_funds_message.h"
#include "player/messages/to_interface/play_response_message.h"
#include "player/wager_control.h"
#include "subsystem/interface_phase.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/message/set_interface_phase_message.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class PlayHandler : public MessageHandler {
public:
  PlayHandler(const std::shared_ptr<MessageSender> &sender,
              const std::shared_ptr<StateMachine> &state_machine,
              const std::shared_ptr<Bank> &bank,
              const std::shared_ptr<WagerControl> &wager_control)
      : sender_(sender),
        state_machine_(state_machine),
        wager_control_(wager_control),
        bank_(bank) {}

  std::string getName() const override {
    return "PlayHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    int wager_amount = wager_control_->getWager();
    if (bank_->getBalance() < wager_amount) {
      sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::Menu));
      return;
    }

    bank_->withdraw(wager_amount);
    sender_->sendMessage(std::make_shared<WagerMessage>("Game", std::to_string(wager_amount)));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", InterfacePhase::InHand));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<Bank> bank_;
};
