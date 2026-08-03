#pragma once

#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/kinds.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>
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

  const StateKind &kind() const override {
    return game_state::Start;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static auto accept_list = std::set<MessageKind>{
      engine_msg::Quit,
      engine_msg::Restart,
      gp_msg::Wager,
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
