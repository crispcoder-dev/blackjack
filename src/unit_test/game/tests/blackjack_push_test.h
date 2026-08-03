#pragma once

#include "game/decks/blackjack_push_test_deck.h"
#include "game/message/messages/to_player/push.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/scripted_game_test.h"

class BlackjackPushTest : public ScriptedGameTest {
public:
  BlackjackPushTest() : ScriptedGameTest(std::make_shared<BlackjackPushTestDeck>()) {
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    // Second table data message is dealer flipping hole card
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PushMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    // Second table data message is dealer flipping hole card
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<PushMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "BlackjackPushTest";
  }
};
