#pragma once

#include "bjlogger.h"
#include "game/messages/to_player/wager_response_message.h"
#include "game/table.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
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
    state_machine_->transition(StateKind::Wager);
    if (!Utils::isInteger(msg->getBody())) {
      logger.LOG(bjlogger::ERROR, "Game::WagerHandler: wager is not an integer");
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
      state_machine_->transition(StateKind::GameStart);
      return;
    }

    int wager_amount = std::stoi(msg->getBody());
    if (wager_amount < min_wager_ || wager_amount > max_wager_) {
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
      state_machine_->transition(StateKind::GameStart);
    } else {
      message_sender_->sendMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
      table_->setPlayerWager(wager_amount);
      state_machine_->transition(StateKind::Deal);
    }
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
  int min_wager_;
  int max_wager_;
};
