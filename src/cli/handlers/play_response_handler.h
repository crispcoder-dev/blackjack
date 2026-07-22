#pragma once

#include "message.h"
#include "message_handler.h"
#include "message_sender.h"
#include "state_kind.h"
#include "state_machine.h"
#include <memory>
#include <string>

class PlayResponseHandler : public MessageHandler {
public:
  PlayResponseHandler(const std::shared_ptr<MessageSender> &sender,
                      const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "PlayResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      state_machine_->transition(StateKind::PlayingHand);
      return;
    }

    if (msg->getBody() == "Rejected") {
      std::cout << "Play hand rejected.\n";
      state_machine_->transition(StateKind::CLIStart);
      return;
    }

    logger.LOG(bjlogger::ERROR, "CLI::PlayResponseHandler: received bad message.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
