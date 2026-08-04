#pragma once

#include "game/message/messages/to_player/lose.h"
#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/stand_test_deck.h"
#include "unit_test/game/scripted_test.h"

class StandTest : public ScriptedGameTest {
public:
  StandTest() : ScriptedGameTest(std::make_shared<StandTestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));

    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<LoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "StandTest";
  }
};
