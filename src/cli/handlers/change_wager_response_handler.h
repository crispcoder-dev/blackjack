#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_kind.h"
#include "state_machine.h"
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
