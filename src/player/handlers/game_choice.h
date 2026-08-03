#pragma once

#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "player/message/messages/to_interface/request_choice.h"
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
