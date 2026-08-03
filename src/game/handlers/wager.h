#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "engine/state_machine.h"
#include "game/message/messages/to_player/wager_response.h"
#include "game/state/kinds.h"
#include "game/table.h"
#include "utils.h"
#include <memory>
#include <string>

class WagerHandler : public MessageHandler {
public:
  WagerHandler(const std::shared_ptr<MessageSender> &sender,
               const std::shared_ptr<StateMachine> &state_machine,
               const std::shared_ptr<Table> &table) {
    message_sender_ = sender;
    state_machine_ = state_machine;
    table_ = table;
    min_wager_ = 25;
    max_wager_ = 1000;
  }

  std::string getName() const override {
    return "WagerHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    state_machine_->transition(game_state::Wager);
    std::string wager = std::string(msg->getBody());
    utils::trim(wager);
    if (!utils::is_integer(wager)) {
      logger.LOG(bjlogger::ERROR, "Game::WagerHandler: wager '" + wager + "' is not an integer");
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
      state_machine_->transition(game_state::Start);
      return;
    }

    int wager_amount = std::stoi(msg->getBody());
    if (wager_amount < min_wager_ || wager_amount > max_wager_) {
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
      state_machine_->transition(game_state::Start);
    } else {
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
      table_->setPlayerWager(wager_amount);
      state_machine_->transition(game_state::Deal);
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
  int min_wager_;
  int max_wager_;
};
