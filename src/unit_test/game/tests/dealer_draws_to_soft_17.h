#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/dealer_draws_to_soft_17_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class DealerDrawsToSoft17Test : public GameStepTest<DealerDrawsToSoft17TestDeck> {
public:
  DealerDrawsToSoft17Test() {
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    // Dealer draws from soft 13 to soft 17, then stands. Player's 18 wins. One TableData: the dealer's draws are folded into it.
    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "DealerDrawsToSoft17Test";
  }
};
