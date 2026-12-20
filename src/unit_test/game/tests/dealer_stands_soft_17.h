#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/dealer_stands_soft_17_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class DealerStandsOnSoft17Test : public GameStepTest<DealerStandsOnSoft17TestDeck> {
public:
  DealerStandsOnSoft17Test() {
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    // Dealer shows Ace+Six (soft 17) and stands, player's 18 wins
    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "DealerStandsOnSoft17Test";
  }
};
