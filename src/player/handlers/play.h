#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/bank.h"
#include "player/message/messages/to_game/wager.h"
#include "player/message/messages/to_interface/insufficient_funds.h"
#include "player/message/messages/to_interface/play_response.h"
#include "player/wager_control.h"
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
    size_t amount = wager_control_->getWager();
    if (bank_->getBalance() < amount) {
      sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    bank_->withdraw(amount);
    logger.LOG(bjlogger::INFO, "Player wagering " + std::to_string(amount));
    sender_->sendMessage(std::make_shared<WagerMessage>("Game", std::to_string(amount)));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<Bank> bank_;
};
