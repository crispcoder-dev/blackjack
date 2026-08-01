#pragma once

#include "bjlogger.h"
#include "state_machine.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_kind.h"
#include <map>
#include <vector>

class Dispatcher {
public:
  Dispatcher(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  void dispatch(const std::shared_ptr<Message> &msg) {
    logger.LOG(bjlogger::INFO, "Dispatcher:: dispatching message " + msg->getName());

    bool bypasses_state_gate = (msg->kind() == MessageKind::SetInterfacePhase);
    if (bypasses_state_gate || state_machine_->getCurrentState()->accept(msg)) {
      for (auto const &h : msg_to_handlers_[msg->kind()]) {
        h->handle(msg);
      }
      return;
    }

    logger.LOG(bjlogger::ERROR, "Dispatcher:: no handler found for " + msg->getName());
  }

  void registerHandler(MessageKind kind, const std::shared_ptr<MessageHandler> &handler) {
    msg_to_handlers_[kind].push_back(handler);
  }

private:
  std::map<MessageKind, std::vector<std::shared_ptr<MessageHandler>>> msg_to_handlers_;
  std::shared_ptr<StateMachine> state_machine_;
};
