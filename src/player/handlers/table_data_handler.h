#pragma once

#include "player/messages/to_interface/display_table_message.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class TableDataHandler : public MessageHandler {
public:
  TableDataHandler(const std::shared_ptr<MessageSender> &sender,
                   const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "TableDataHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    message_sender_->sendMessage(std::make_shared<DisplayTableMessage>("Interface", msg->getBody()));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
