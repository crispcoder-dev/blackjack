#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "player/state/kinds.h"
#include <memory>
#include <string>

class PlayerRestartHandler : public MessageHandler {
public:
  PlayerRestartHandler(const std::shared_ptr<MessageSender> &sender,
                       const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayerRestartHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(player_state::Start);
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
