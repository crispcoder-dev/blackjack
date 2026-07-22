#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "player/messages/to_interface/cli_round_completed_message.h"
#include "state_kind.h"
#include "state_machine.h"
#include <memory>
#include <string>

class RoundCompletedHandler : public MessageHandler {
public:
  RoundCompletedHandler(const std::shared_ptr<MessageSender> &sender,
                        const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "RoundCompletedHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(StateKind::PlayerStart);
    message_sender_->sendMessage(std::make_shared<CLIRoundCompletedMessage>("CLI", ""));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
