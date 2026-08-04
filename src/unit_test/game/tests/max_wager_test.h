#pragma once

#include "game/decks/test_deck.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/scripted_test.h"

class MaxWagerTest : public ScriptedGameTest {
public:
  MaxWagerTest() : ScriptedGameTest(std::make_shared<TestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "1000"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));
  }

  std::string getName() const override {
    return "MaxWagerTest";
  }
};
