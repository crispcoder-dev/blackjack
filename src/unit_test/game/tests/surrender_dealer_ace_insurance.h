#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/insurance_response.h"
#include "player/message/messages/to_game/surrender.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/surrender_dealer_ace_insurance_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class SurrenderDealerAceInsuranceTest : public GameStepTest<SurrenderDealerAceInsuranceTestDeck> {
public:
  SurrenderDealerAceInsuranceTest() {
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::InsuranceOffer);

    // Insurance accepted, dealer has no blackjack: the bet loses, play continues
    send(std::make_shared<InsuranceResponseMessage>("Game", "Accepted"))
        .expect("Player", gp_msg::InsuranceResult, "Lose")
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    send(std::make_shared<PlayerSurrenderMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::GameSurrender, "1|1|12")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "SurrenderDealerAceInsuranceTest";
  }
};
