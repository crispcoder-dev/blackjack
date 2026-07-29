#pragma once

#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class CashInResponseHandler : public MessageHandler {
public:
  CashInResponseHandler(const std::shared_ptr<MessageSender> &sender,
                        const std::shared_ptr<StateMachine> &state_machine) {
    message_sender_ = sender;
    state_machine_ = state_machine;
  }

  std::string getName() const override {
    return "CashInReponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (msg->getBody() == "Accepted") {
      state_machine_->transition(StateKind::CLIStart);
      return;
    }

    if (msg->getBody() == "Rejected") {
      std::cout << "Error cashing in...\n";
      logger.LOG(bjlogger::ERROR, "Error cashing in...");
      state_machine_->transition(StateKind::CLIStart);
      return;
    }

    logger.LOG(bjlogger::ERROR, "CLI::CashInResponseHandler: received bad message.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
};
