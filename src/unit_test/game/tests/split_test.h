#pragma once

#include "game/decks/split_test_deck.h"
#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/win.h"
#include "player/message/messages/to_game/hit.h"
#include "player/message/messages/to_game/split.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/scripted_test.h"

class SplitTest : public ScriptedGameTest {
public:
  SplitTest() : ScriptedGameTest(std::make_shared<SplitTestDeck>()) {
    // Wager, Split, Stand, Hit, Stand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<SplitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<WinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<WinMessage>("Player", "50"));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    // Wager, Split, Stand, Hit, Stand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<SplitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<HitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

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
