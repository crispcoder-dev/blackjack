#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/wager.h"
#include "test/component/game/decks/test_deck.h"
#include "test/step/game.h"
#include <memory>
#include <string>

class EmptyWagerTest : public GameStepTest<TestDeck> {
public:
  EmptyWagerTest() {
    send(std::make_shared<WagerMessage>("Game", ""))
        .expect("Player", gp_msg::WagerResponse, "Rejected");
  }

  std::string getName() const override {
    return "EmptyWagerTest";
  }
};
