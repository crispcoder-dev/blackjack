#pragma once

#include "bjlogger.h"
#include "engine/message/handler.h"
#include "engine/message/message.h"
#include "engine/message/sender.h"
#include "game/message/messages/to_player/hand_outcome.h"
#include "interface/gp_msg.h"
#include "player/bank.h"
#include "player/message/messages/to_interface/display_hand_outcome.h"
#include <memory>
#include <string>

class HandOutcomeHandler : public MessageHandler {
public:
  HandOutcomeHandler(const std::shared_ptr<MessageSender> &sender,
                     const std::shared_ptr<Bank> &bank) {
    message_sender_ = sender;
    bank_ = bank;
  }

  std::string getName() const override {
    return "HandOutcomeHandler";
  }

  void handle(const std::shared_ptr<Message> &msg) override {
    HandOutcomeMessage outcome_msg(msg->getRecipient(), msg->getBody(), msg->kind());
    bank_->add(outcome_msg.payout());

    message_sender_->sendMessage(
        DisplayHandOutcomeMessage::to(
            "Interface",
            toOutcomeLabel(msg->kind()),
            outcome_msg.payout(),
            bank_->getBalance()));
  }

private:
  static std::string toOutcomeLabel(const MessageKind &kind) {
    if (kind == gp_msg::Blackjack) {
      return "Blackjack";
    }
    if (kind == gp_msg::Win) {
      return "Win";
    }
    if (kind == gp_msg::Lose) {
      return "Lose";
    }
    if (kind == gp_msg::Bust) {
      return "Bust";
    }
    if (kind == gp_msg::Push) {
      return "Push";
    }
    if (kind == gp_msg::GameSurrender) {
      return "Surrender";
    }

    return "Unknown";
  }

private:
  std::shared_ptr<MessageSender> message_sender_;
  std::shared_ptr<Bank> bank_;
};
