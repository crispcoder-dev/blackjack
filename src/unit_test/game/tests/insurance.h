#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/insurance_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class InsuranceTest : public GameStepTest<InsuranceTestDeck> {
public:
  InsuranceTest() {
    // Start Hand
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    // Insurance bet accepted
    send(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"))
        // Insurance bet win
        .expect("Player", gp_msg::InsuranceResult, "Win")
        // Hand lose
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Lose, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);

    // Start Hand
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    // Insurance bet rejected
    send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"))
        // Hand lose
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Lose, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);

    // Start Hand
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    // Insurance bet accepted
    send(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"))
        // Insurance bet lose
        .expect("Player", gp_msg::InsuranceResult, "Lose")
        // No dealer blackjack, so play continues
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    // Hand win
    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);

    // Start Hand
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    // Insurance bet rejected
    send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"))
        // No dealer blackjack, so play continues
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    // Hand lose
    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Lose, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "InsuranceTest";
  }
};
