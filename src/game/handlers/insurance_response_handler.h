#pragma once

#include "bjlogger.h"
#include "game/messages/to_player/insurance_result_message.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/table.h"
#include "subsystem/message/message.h"
#include "subsystem/message/message_handler.h"
#include "subsystem/message/message_sender.h"
#include "subsystem/state/state_kind.h"
#include "subsystem/state_machine.h"
#include <memory>
#include <string>

class InsuranceResponseHandler : public MessageHandler {
public:
  InsuranceResponseHandler(const std::shared_ptr<MessageSender> &message_sender,
                           const std::shared_ptr<StateMachine> &state_machine,
                           const std::shared_ptr<Table> &table) {
    message_sender_ = message_sender;
    state_machine_ = state_machine;
    table_ = table;
  }

  std::string getName() const override {
    return "InsuranceResponseHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    if (!table_->playerCanInsure()) {
      logger.LOG(bjlogger::ERROR, "Game::InsuranceResponseHandler: insurance not allowed in current state.");
      state_machine_->transition(StateKind::PlayerTurn);
      return;
    }

    if (msg->getBody() == "Accepted") {

      if (table_->checkDealerNatural()) {
        message_sender_->sendMessage(std::make_shared<InsuranceResultMessage>("Player", "Win"));
        table_->setDealerHoleCardFaceUp();
        message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));
        state_machine_->transition(StateKind::Showdown);
        return;
      }

      message_sender_->sendMessage(std::make_shared<InsuranceResultMessage>("Player", "Lose"));
      state_machine_->transition(StateKind::PlayerTurn);
      return;
    }

    if (msg->getBody() == "Rejected") {
      if (table_->checkDealerNatural()) {
        message_sender_->sendMessage(std::make_shared<TableDataMessage>("Player", table_->encode()));
        state_machine_->transition(StateKind::Showdown);
        return;
      }

      state_machine_->transition(StateKind::PlayerTurn);
      return;
    }

    logger.LOG(bjlogger::ERROR, "Game::InsuranceResponseHandler: bad message received.");
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<StateMachine> state_machine_;
  std::shared_ptr<Table> table_;
};
