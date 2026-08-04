#pragma once

#include "player/message/messages/to_game/surrender.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/surrender_test_deck.h"
#include "unit_test/game/scripted_test.h"

class SurrenderTest : public ScriptedGameTest {
public:
  SurrenderTest() : ScriptedGameTest(std::make_shared<SurrenderTestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "SurrenderTest";
  }
};
