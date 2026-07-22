#pragma once

#include "message.h"
#include "message_sender.h"
#include "state.h"
#include "state_kind.h"
#include "state_machine.h"
#include "table.h"
#include <set>

class GameStartState : public State {
public:
  GameStartState(const std::shared_ptr<MessageSender> &message_sender,
                 const std::shared_ptr<StateMachine> &state_machine,
                 const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  StateKind kind() const override {
    return StateKind::GameStart;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static auto accept_list = std::set<MessageKind>{
      MessageKind::Wager,
      MessageKind::Restart,
      MessageKind::Quit
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    table_->clearHands();
    table_->resetIndex();
    if (table_->isTimeToShuffle()) {
      table_->shuffleDeck();
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
