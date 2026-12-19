#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/hit.h"
#include "player/message/messages/to_game/split.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/split_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class SplitTest : public GameStepTest<SplitTestDeck> {
public:
  SplitTest() {
    // Wager, Split, Stand on both hands, both hands win
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSplit\nDouble Down\n");

    send(std::make_shared<SplitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::Win, "1|2|50")
        .expect("Player", gp_msg::RoundCompleted);

    // Wager, Split, Stand, Hit, Stand
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSplit\nDouble Down\n");

    send(std::make_shared<SplitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Lose, "1|1|0")
        .expect("Player", gp_msg::Lose, "1|2|0")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "SplitTest";
  }
};
