#pragma once

#include "player/bank.h"
#include "player/messages/to_interface/display_hand_result_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class PlayerBustHandler : public MessageHandler {
public:
  PlayerBustHandler(const std::shared_ptr<MessageSender> &sender,
                    const std::shared_ptr<StateMachine> &state_machine,
                    const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    bank_ = bank;
  }

  std::string getName() const override {
    return "PlayerBustHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    std::string display_message = "Player Bust";
    std::string balance = std::to_string(bank_->getBalance());
    display_message = display_message + "\nBalance is " + balance + "\n";
    message_sender_->sendMessage(std::make_shared<DisplayHandResultMessage>("CLI", display_message));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Bank> bank_;
};
