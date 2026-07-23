#pragma once

#include "game.h"
#include "message_sender.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/insurance_response_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/wager_message.h"
#include "push_test_deck.h"
#include "test.h"

class PushTest : public Test {
public:
  PushTest() {
    // Test 1
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerPushMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Test 2
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<HitMessage>("Game", "25"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerPushMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Test 3
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<HitMessage>("Game", "25"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerPushMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Test 4
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));

    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerPushMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "PushTest";
  }

  void setup(const std::shared_ptr<MessageSender> &msg_sender,
             const std::shared_ptr<MessageReceiver> &game_msg_receiver) override {
    game_ = std::make_shared<Game>(msg_sender, game_msg_receiver);
    deck_ = std::make_shared<PushTestDeck>();
    game_->getTable()->setDeck(deck_);
    setTarget(game_);
  }

private:
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<Game> game_;
};
