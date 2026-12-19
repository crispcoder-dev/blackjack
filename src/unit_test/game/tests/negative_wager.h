#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class NegativeWagerTest : public GameStepTest<TestDeck> {
public:
  NegativeWagerTest() {
    send(std::make_shared<WagerMessage>("Game", "-100"))
        .expect("Player", gp_msg::WagerResponse, "Rejected");
  }

  std::string getName() const override {
    return "NegativeWagerTest";
  }
};
