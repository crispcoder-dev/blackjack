#pragma once

#include "bjlogger.h"
#include "message.h"
#include "message_handler.h"
#include "message_kind.h"
#include "state_machine.h"
#include <map>
#include <string>
#include <vector>

class Dispatcher {
public:
  Dispatcher(const std::shared_ptr<StateMachine> &state_machine) {
    state_machine_ = state_machine;
  }

  void dispatch(const std::shared_ptr<Message> &msg) {
    logger.LOG(bjlogger::INFO, "Dispatcher:: dispatching message " + msg->getName());
    if (state_machine_->getCurrentState()->accept(msg)) {
      logger.LOG(bjlogger::INFO, "Dispatcher:: message " + msg->getName() + "accepted ");
      auto handlers = msg_to_handlers_[msg->kind()];
      for (auto const &h : handlers) {
        h->handle(msg);
      }
    } else {
      logger.LOG(bjlogger::ERROR, "Dispatcher:: no handler found for " + msg->getName());
    }
  }

  void registerHandler(MessageKind kind, const std::shared_ptr<MessageHandler> &handler) {
    msg_to_handlers_[kind].push_back(handler);
  }

private:
  std::map<MessageKind, std::vector<std::shared_ptr<MessageHandler>>> msg_to_handlers_;
  std::shared_ptr<StateMachine> state_machine_;
};
