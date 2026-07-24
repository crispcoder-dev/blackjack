#pragma once

#include "game.h"
#include "game/messages/to_player/player_win_message.h"
#include "message_sender.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/split_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/wager_message.h"
#include "scripted_game_test.h"
#include "split_test_deck.h"

class SplitTest : public ScriptedGameTest {
public:
  SplitTest() : ScriptedGameTest(std::make_shared<SplitTestDeck>()) {
    // Wager, Split, Stand, Hit, Stand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<SplitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerWinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<PlayerWinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));

    // Wager, Split, Stand, Hit, Stand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<SplitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<HitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerLoseMessage>("Player", "0"));
    addResponseMessage(std::make_shared<PlayerLoseMessage>("Player", "0"));
    addResponseMessage(std::make_shared<RoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "SplitTest";
  }
};
