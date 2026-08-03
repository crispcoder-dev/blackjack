#pragma once

#include "engine/message/kinds.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state/kind.h"
#include "engine/state/state.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/game_choice.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include <memory>
#include <set>
#include <string>

class PlayerTurnState : public State {
public:
  PlayerTurnState(const std::shared_ptr<MessageSender> &message_sender,
                  const std::shared_ptr<StateMachine> &state_machine,
                  const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  const StateKind &kind() const override {
    return game_state::PlayerTurn;
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    static auto accept_list = std::set<MessageKind>{
      engine_msg::Quit,
      engine_msg::Restart,
      gp_msg::Hit,
      gp_msg::DoubleDown,
      gp_msg::Split,
      gp_msg::PlayerSurrender,
      gp_msg::Stand
    };
    return accept_list.count(msg->kind()) > 0;
  }

  void onEntry() override {
    if (table_->checkPlayerHas21()) {
      if (table_->nextHand()) {
        state_machine_->transition(game_state::PlayerTurn);
        return;
      }

      state_machine_->transition(game_state::DealerTurn);
      return;
    }

    std::string options = "";
    if (table_->playerCanHit()) {
      options += "Hit\n";
    }
    if (table_->playerCanStand()) {
      options += "Stand\n";
    }
    if (table_->playerCanSplit()) {
      options += "Split\n";
    }
    if (table_->playerCanSurrender()) {
      options += "Surrender\n";
    }
    if (table_->playerCanDoubleDown()) {
      options += "Double Down\n";
    }
    if (options == "") {
      state_machine_->transition(game_state::DealerTurn);
      return;
    }
    message_sender_->sendMessage(std::make_shared<GameChoiceMessage>("Player", options));
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
