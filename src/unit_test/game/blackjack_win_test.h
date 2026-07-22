#pragma once

#include "blackjack_win_test_deck.h"
#include "game.h"
#include "message_sender.h"
#include "test.h"

#include "game/messages/to_player/wager_response_message.h"
#include "player/messages/to_game/wager_message.h"

class BlackjackWinTest : public Test {
public:
  BlackjackWinTest() {
    setName("BlackjackWinTest");

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerBlackjackMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerBlackjackMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerBlackjackMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(
        std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerBlackjackMessage>("Player", ""));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
  }

  void setup(const std::shared_ptr<MessageSender> &msg_sender,
             const std::shared_ptr<MessageReceiver> &game_msg_receiver) override {
    game_ = std::make_shared<Game>(msg_sender, game_msg_receiver);
    deck_ = std::make_shared<BlackjackWinTestDeck>();
    game_->getTable()->setDeck(deck_);
    setTarget(game_);
  }

private:
  std::shared_ptr<Deck> deck_;
  std::shared_ptr<Game> game_;
  std::shared_ptr<MessageSender> msg_sender_;
};
