#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "player/messages/to_interface/request_input_message.h"
#include "state_machine.h"
#include <memory>
#include <string>

class PlayerChoiceHandler : public MessageHandler {
public:
  PlayerChoiceHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayerChoiceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<RequestInputMessage>("CLI", msg->getBody()));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
