#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/hit.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/bust_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class BustTest : public GameStepTest<BustTestDeck> {
public:
  BustTest() {
    // Test 1
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Bust, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);

    // Test 2
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Bust, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);

    // Test 3
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Bust, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);

    // Test 4
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSurrender\nDouble Down\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\n");

    send(std::make_shared<HitMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Bust, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "BustTest";
  }
};
