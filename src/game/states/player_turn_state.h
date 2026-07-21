#pragma once

#include "game/messages/to_player/player_choice_message.h"
#include "message.h"
#include "message_sender.h"
#include "state.h"
#include "state_machine.h"
#include "table.h"
#include <memory>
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

  std::string getName() const override {
    return "PlayerTurnState";
  }

  bool accept(const std::shared_ptr<Message> &msg) override {
    std::string name = msg->getName();
    return name == "RestartMessage" || name == "QuitMessage" ||
           name == "HitMessage" || name == "DoubleDownMessage" ||
           name == "SplitMessage" || name == "SurrenderMessage" ||
           name == "StandMessage";
  }

  void onEntry() override {
    if (table_->checkPlayerHas21()) {
      if (table_->nextHand()) {
        state_machine_->transition("PlayerTurnState");
      } else {
        state_machine_->transition("DealerTurnState");
      }
    } else {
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
        state_machine_->transition("DealerTurnState");
        return;
      }
      message_sender_->sendMessage(std::make_shared<PlayerChoiceMessage>("Player", options));
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
