#pragma once

#include "bjlogger.h"
#include "player/bank.h"
#include "player/messages/to_game/double_down_message.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/split_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/surrender_message.h"
#include "player/messages/to_interface/insufficient_funds_message.h"
#include "player/messages/to_interface/request_input_message.h"
#include "player/wager_control.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class InputMessageHandler : public MessageHandler {
public:
  InputMessageHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<StateMachine> &state_machine,
                      const std::shared_ptr<Bank> &bank,
                      const std::shared_ptr<WagerControl> &wager_control) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
    wager_control_ = wager_control;
  }

  std::string getName() const override {
    return "InputMessageHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string input = msg->getBody();

    if (input == "Hit") {
      message_sender_->sendMessage(std::make_shared<HitMessage>("Game", ""));
      return;
    }

    if (input == "Stand") {
      message_sender_->sendMessage(std::make_shared<StandMessage>("Game", ""));
      return;
    }

    if (input == "DoubleDown") {
      if (bank_->getBalance() >= wager_control_->getWager()) {
        int wager = wager_control_->getWager();
        bank_->withdraw(wager);
        message_sender_->sendMessage(std::make_shared<DoubleDownMessage>("Game", std::to_string(wager)));
      } else {
        message_sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("CLI", "Not enough cash to double down."));
        message_sender_->sendMessage(std::make_shared<RequestInputMessage>("CLI", ""));
      }
      return;
    }

    if (input == "Split") {
      if (bank_->getBalance() >= wager_control_->getWager()) {
        int wager = wager_control_->getWager();
        bank_->withdraw(wager);
        message_sender_->sendMessage(std::make_shared<SplitMessage>("Game", std::to_string(wager)));
      } else {
        message_sender_->sendMessage(std::make_shared<InsufficientFundsMessage>("CLI", "Not enough cash to Split."));
        message_sender_->sendMessage(std::make_shared<RequestInputMessage>("CLI", ""));
      }
      return;
    }

    if (input == "Surrender") {
      message_sender_->sendMessage(std::make_shared<SurrenderMessage>("Game", ""));
      return;
    }

    logger.LOG(bjlogger::ERROR, "Player::InputMessageHandler: bad message received.");
    message_sender_->sendMessage(std::make_shared<RequestInputMessage>("CLI", ""));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
  std::shared_ptr<WagerControl> wager_control_;
};
