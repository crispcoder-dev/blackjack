#pragma once

#include "game.h"
#include "message_sender.h"
#include "test.h"
#include "test_deck.h"

class ReshuffleDeckTest : public Test {
public:
  ReshuffleDeckTest() {
    // TODO: Deal cards until reshuffle is called and assert that all 52 cards
    // are unique, and every card is accounted for.
  }

  std::string getName() const override {
    return "ReshuffleDeckTest";
  }

  void setup(const std::shared_ptr<MessageSender> &msg_sender,
             const std::shared_ptr<MessageReceiver> &game_msg_receiver) override {
    game_ = std::make_shared<Game>(msg_sender, game_msg_receiver);
    deck_ = std::make_shared<TestDeck>();
    game_->getTable()->setDeck(deck_);
    setTarget(game_);
  }

private:
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<Game> game_;
};
