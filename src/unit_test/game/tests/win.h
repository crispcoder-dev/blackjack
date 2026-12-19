#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/hit.h"
#include "player/message/messages/to_game/stand.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/win_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class WinTest : public GameStepTest<WinTestDeck> {
public:
  WinTest() {
    // Player stands
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);

    // Player hits, then stands,
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        // Second Table Data Message is to update table after dealer drawing
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);

    // Player stands
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSplit\nDouble Down\n");

    send(std::make_shared<StandMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|50")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "WinTest";
  }
};
