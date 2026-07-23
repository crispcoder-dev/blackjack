#pragma once

#include "game.h"
#include "game/messages/to_player/round_completed_message.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/messages/to_player/wager_response_message.h"
#include "insurance_test_deck.h"
#include "message_sender.h"
#include "player/messages/to_game/insurance_response_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/wager_message.h"
#include "test.h"

class InsuranceTest : public Test {
public:
  InsuranceTest() {
    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
    // Insurance bet accepted and win
    addResponseMessage(std::make_shared<InsuranceResultMessage>("Player", ""));

    // Hand lose
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerLoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
    // Insurance bet rejected

    // Hand lose
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerLoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
    // Insurance bet accepted and lose
    addResponseMessage(std::make_shared<InsuranceResultMessage>("Player", ""));

    // Hand win
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerWinMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
    // Insurance bet rejected

    // Hand Lose
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerLoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "InsuranceTest";
  }

  void setup(const std::shared_ptr<MessageSender> &msg_sender,
             const std::shared_ptr<MessageReceiver> &game_msg_receiver) override {
    game_ = std::make_shared<Game>(msg_sender, game_msg_receiver);
    deck_ = std::make_shared<InsuranceTestDeck>();
    game_->getTable()->setDeck(deck_);
    setTarget(game_);
  }

private:
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<Game> game_;
};
