#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/surrender.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/surrender_dealer_ace_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class SurrenderDealerAceTest : public GameStepTest<SurrenderDealerAceTestDeck> {
public:
  SurrenderDealerAceTest() {
    // Hard 16 vs dealer soft 16, insurance declined
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"))
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    send(std::make_shared<PlayerSurrenderMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::GameSurrender, "1|1|12")
        .expect("Player", gp_msg::RoundCompleted);

    // Soft 18 vs dealer soft 20 (not a blackjack)
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"))
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    send(std::make_shared<PlayerSurrenderMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::GameSurrender, "1|1|12")
        .expect("Player", gp_msg::RoundCompleted);

    // Pair of Eights: Surrender is listed after Split
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    send(std::make_shared<InsuranceResponseMessage>("Game", "Rejected"))
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSplit\nSurrender\nDouble Down\n");

    send(std::make_shared<PlayerSurrenderMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::GameSurrender, "1|1|12")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "SurrenderDealerAceTest";
  }
};
