#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_kind.h"
#include "state_machine.h"
#include <memory>
#include <string>

#include "cli/messages/to_player/play_hand_message.h"

class PlayHandHandler : public MessageHandler {
public:
  PlayHandHandler(const std::shared_ptr<MessageSender> &sender,
                  const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayHandHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<PlayHandMessage>("Player", ""));
    state_machine_->transition(StateKind::Wait);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
