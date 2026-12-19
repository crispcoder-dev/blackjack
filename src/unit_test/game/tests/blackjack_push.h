#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/blackjack_push_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class BlackjackPushTest : public GameStepTest<BlackjackPushTestDeck> {
public:
  BlackjackPushTest() {
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        // Second table data message is dealer flipping hole card
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Push, "1|1|25")
        .expect("Player", gp_msg::RoundCompleted);

    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        // Second table data message is dealer flipping hole card
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Push, "1|1|25")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "BlackjackPushTest";
  }
};
