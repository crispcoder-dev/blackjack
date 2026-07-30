#pragma once

#include "bjlogger.h"
#include "subsystem/message/message.h"
#include "subsystem/state/state.h"
#include "subsystem/state/state_kind.h"
#include <memory>
#include <set>

class WaitState : public State {
public:
  WaitState() {}

  StateKind kind() const override {
    return StateKind::Wait;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    auto accept_list = std::set<MessageKind>{
      MessageKind::Restart,
      MessageKind::Quit,
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    logger.LOG(bjlogger::INFO, "Subsystem: entering default wait state.");
  }
};
