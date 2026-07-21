#pragma once

#include "message.h"
#include "message_sender.h"
#include "state.h"
#include "state_machine.h"
#include "table.h"
#include <memory>
#include <string>

class WagerState : public State {
public:
  WagerState(const std::shared_ptr<MessageSender> &message_sender,
             const std::shared_ptr<StateMachine> &state_machine,
             const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "WagerState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "RestartMessage" || name == "QuitMessage";
  }

  void onEntry() override {}

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
