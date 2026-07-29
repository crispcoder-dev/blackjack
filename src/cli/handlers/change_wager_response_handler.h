#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class ChangeWagerResponseHandler : public MessageHandler {
public:
  ChangeWagerResponseHandler(const std::shared_ptr<MessageSender> &sender,
                             const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "ChangeWagerResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted" || msg->getBody() == "Rejected") {
      state_machine_->transition(StateKind::CLIStart);
      return;
    }

    logger.LOG(bjlogger::ERROR, "CLI:ChangeWagerResponseHandler: received bad message.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
