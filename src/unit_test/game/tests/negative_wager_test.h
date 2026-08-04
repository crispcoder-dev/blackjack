#pragma once

#include "game/decks/test_deck.h"
#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/scripted_test.h"

class NegativeWagerTest : public ScriptedGameTest {
public:
  NegativeWagerTest() : ScriptedGameTest(std::make_shared<TestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "-100"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Rejected"));
  }

  std::string getName() const override {
    return "NegativeWagerTest";
  }
};
