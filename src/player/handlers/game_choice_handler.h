#pragma once

#include "player/messages/to_interface/request_choice_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include <memory>
#include <string>

class GameChoiceHandler : public MessageHandler {
public:
  GameChoiceHandler(const std::shared_ptr<MessageSender> &sender)
      : sender_(sender) {}

  std::string getName() const override {
    return "PlayerChoiceHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    sender_->sendMessage(std::make_shared<RequestChoiceMessage>("Interface", msg->getBody()));
  }

private:
  std::shared_ptr<MessageSender> sender_;
};
