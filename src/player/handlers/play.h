#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/messages/set_interface_phase.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "interface/phase_kinds.h"
#include "player/bank.h"
#include "player/insurance_bet.h"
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
              const std::shared_ptr<WagerControl> &wager_control,
              const std::shared_ptr<InsuranceBet> &insurance_bet)
      : sender_(sender),
        state_machine_(state_machine),
        wager_control_(wager_control),
        bank_(bank),
        insurance_bet_(insurance_bet) {}

  std::string getName() const override {
    return "PlayHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    // An insurance bet belongs to one round. Drop any left over from the last one.
    insurance_bet_->clear();

    size_t amount = wager_control_->getWager();
    if (!bank_->withdraw(amount)) {
      sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("Interface", "Not enough cash"));
      sender_->sendMessage(std::make_shared<PlayResponseMessage>("Interface", "Rejected"));
      sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Menu));
      return;
    }

    logger.LOG(bjlogger::INFO, "Player wagering " + std::to_string(amount));
    sender_->sendMessage(std::make_shared<WagerMessage>("Game", std::to_string(amount)));
    sender_->sendMessage(SetInterfacePhaseMessage::to("Interface", bj_phase::Play));
  }

private:
  std::shared_ptr<MessageSender> sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<WagerControl> wager_control_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<InsuranceBet> insurance_bet_;
};
