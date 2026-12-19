#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class MaxWagerTest : public GameStepTest<TestDeck> {
public:
  MaxWagerTest() {
    send(std::make_shared<WagerMessage>("Game", "1000"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");
  }

  std::string getName() const override {
    return "MaxWagerTest";
  }
};
