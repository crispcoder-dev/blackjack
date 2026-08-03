#pragma once

#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/wager.h"
#include "scripted_game_test.h"
#include "unit_test/game/decks/test_deck.h"

class ZeroWagerTest : public ScriptedGameTest {
public:
  ZeroWagerTest() : ScriptedGameTest(std::make_shared<TestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "0"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
  }

  std::string getName() const override {
    return "ZeroWagerTest";
  }
};
