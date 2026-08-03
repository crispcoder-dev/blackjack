#pragma once

#include "engine/message/handler.h"
#include "engine/message/kind.h"
#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/state_machine.h"
#include <cassert>
#include <map>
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
  }

  void registerHandler(const MessageKind &kind, const std::shared_ptr<MessageHandler> &handler) {
    assert(handler != nullptr && "Dispatcher attempted to register a null handler.");
    msg_to_handlers_[kind].push_back(handler);
  }

private:
  std::map<MessageKind, std::vector<std::shared_ptr<MessageHandler>>> msg_to_handlers_;
  std::shared_ptr<StateMachine> state_machine_;
};
