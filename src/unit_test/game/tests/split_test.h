#pragma once

#include "game/decks/split_test_deck.h"
#include "game/messages/to_player/lose_message.h"
#include "game/messages/to_player/win_message.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/split_message.h"
#include "player/messages/to_game/stand_message.h"
#include "player/messages/to_game/wager_message.h"
#include "scripted_game_test.h"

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
    addResponseMessage(std::make_shared<WinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<WinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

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
    addResponseMessage(std::make_shared<LoseMessage>("Player", "0"));
    addResponseMessage(std::make_shared<LoseMessage>("Player", "0"));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "SplitTest";
  }
};
