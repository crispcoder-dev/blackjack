#pragma once

#include "game.h"
#include "message_sender.h"
#include "surrender_test_deck.h"
#include "test.h"

class SurrenderTest : public Test {
public:
  SurrenderTest() {
    setName("SurrenderTest");

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
    addMessage(std::make_shared<SurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(
        std::make_shared<PlayerSurrenderedMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
    addMessage(std::make_shared<SurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(
        std::make_shared<PlayerSurrenderedMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
    addMessage(std::make_shared<SurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(
        std::make_shared<PlayerSurrenderedMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
  }

  void setup(std::shared_ptr<MessageSender> msg_sender,
             std::shared_ptr<MessageReceiver> game_msg_receiver) {
    game_ = std::make_shared<Game>(msg_sender, game_msg_receiver);
    deck_ = std::make_shared<SurrenderTestDeck>();
    game_->getTable()->setDeck(deck_);
    setTarget(game_);
  }

private:
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<Game> game_;
  std::shared_ptr<MessageSender> msg_sender_;
};
