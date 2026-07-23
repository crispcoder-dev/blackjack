#pragma once

#include "game.h"
#include "game/messages/to_player/wager_response_message.h"
#include "message_sender.h"
#include "player/messages/to_game/wager_message.h"
#include "test.h"
#include "test_deck.h"

class NegativeWagerTest : public Test {
public:
  NegativeWagerTest() {
    addMessage(std::make_shared<WagerMessage>("Game", "-100"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
  }

  std::string getName() const override {
    return "NegativeWagerTest";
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
