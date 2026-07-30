#pragma once

#include "player/messages/to_game/surrender_message.h"
#include "player/messages/to_game/wager_message.h"
#include "scripted_game_test.h"
#include "unit_test/game/decks/surrender_test_deck.h"

class SurrenderTest : public ScriptedGameTest {
public:
  SurrenderTest() : ScriptedGameTest(std::make_shared<SurrenderTestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<PlayerSurrenderMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerSurrenderMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "SurrenderTest";
  }
};
