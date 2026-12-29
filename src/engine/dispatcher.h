#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state_machine.h"
#include <cassert>
#include <map>
#include <string>
#include <vector>

class Dispatcher {
public:
  Dispatcher(const std::shared_ptr<StateMachine> &state_machine)
      : state_machine_(state_machine) {}

  void dispatch(const std::shared_ptr<Message> &msg) {
    bool bypasses_state_gate = (msg->kind() == engine_msg::SetInterfacePhase);
    if (bypasses_state_gate || state_machine_->getCurrentState()->accept(msg)) {
      for (auto const &h : msg_to_handlers_[msg->kind()]) {
        h->handle(msg);
      }
      return;
    }

    // The state does not take this message now, so it is dropped. Logged so
    // a message that did nothing can be traced. The sender is empty for a
    // message that did not come over a connection.
    const std::string sender = msg->getSender().empty() ? "" : " from " + msg->getSender();
    logger.LOG(bjlogger::WARN, state_machine_->getName() + ": dropped " + msg->getName() + sender +
                                   ", not accepted in state " + state_machine_->getCurrentState()->getName());
  }

  void registerHandler(const MessageKind &kind, const std::shared_ptr<MessageHandler> &handler) {
    assert(handler != nullptr && "Dispatcher attempted to register a null handler.");
    msg_to_handlers_[kind].push_back(handler);
  }

private:
  std::map<MessageKind, std::vector<std::shared_ptr<MessageHandler>>> msg_to_handlers_;
  std::shared_ptr<StateMachine> state_machine_;
};
