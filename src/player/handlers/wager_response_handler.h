#pragma once

#include "bjlogger.h"
#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "player/messages/to_interface/play_response_message.h"
#include "state_kind.h"
#include "state_machine.h"
#include <memory>
#include <string>

class WagerResponseHandler : public MessageHandler {
public:
  WagerResponseHandler(const std::shared_ptr<MessageSender> &message_sender,
                       const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "WagerResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      message_sender_->sendMessage(std::make_shared<PlayResponseMessage>("CLI", "Accepted"));
      state_machine_->transition(StateKind::Play);
      return;
    }

    if (msg->getBody() == "Rejected") {
      message_sender_->sendMessage(std::make_shared<PlayResponseMessage>("CLI", "Rejected"));
      state_machine_->transition(StateKind::PlayerStart);
      return;
    }

    logger.LOG(bjlogger::ERROR, "Player::WagerResponseHandler: bad message received");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
