#pragma once

#include "game/decks/insurance_test_deck.h"
#include "game/message/messages/to_player/round_completed.h"
#include "game/message/messages/to_player/table_data.h"
#include "game/message/messages/to_player/wager_response.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/scripted_test.h"

class InsuranceTest : public ScriptedGameTest {
public:
  InsuranceTest() : ScriptedGameTest(std::make_shared<InsuranceTestDeck>()) {
    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    // Insurance bet accepted
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
    // Insurance bet win
    addResponseMessage(std::make_shared<InsuranceResultMessage>("Player", ""));

    // Hand lose
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<LoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    // Insurance bet rejected
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));

    // Hand lose
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<LoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    // Insurance bet accepted
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"));
    // Insurance bet lose
    addResponseMessage(std::make_shared<InsuranceResultMessage>("Player", ""));

    // Hand win
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));
    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<WinMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));

    // Start Hand
    addMessage(std::make_shared<WagerMessage>("Game", "25"));
    addResponseMessage(std::make_shared<WagerResponseMessage>("Player", "Accepted"));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<InsuranceOfferMessage>("Player", ""));
    // Insurance bet rejected
    addMessage(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"));

    // Hand Lose
    addResponseMessage(std::make_shared<GameChoiceMessage>("Player", ""));
    addMessage(std::make_shared<StandMessage>("Game", ""));
    addResponseMessage(std::make_shared<TableDataMessage>("Player", ""));
    addResponseMessage(std::make_shared<LoseMessage>("Player", ""));
    addResponseMessage(std::make_shared<GameRoundCompletedMessage>("Player", ""));
  }

  std::string getName() const override {
    return "InsuranceTest";
  }
};
