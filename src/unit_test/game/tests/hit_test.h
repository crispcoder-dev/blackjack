#pragma once

#include "game/decks/test_deck.h"
#include "game/messages/to_player/player_choice_message.h"
#include "game/messages/to_player/table_data_message.h"
#include "game/messages/to_player/wager_response_message.h"
#include "player/messages/to_game/hit_message.h"
#include "player/messages/to_game/wager_message.h"
#include "scripted_game_test.h"

class HitTest : public ScriptedGameTest {
public:
  HitTest() : ScriptedGameTest(std::make_shared<TestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));

    addMessage(std::make_shared<HitMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PlayerChoiceMessage>("Player", ""));
  }

  std::string getName() const override {
    return "HitTest";
  }
};
