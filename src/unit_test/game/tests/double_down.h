#pragma once

#include "interface/gp_msg.h"
#include "player/message/messages/to_game/double_down.h"
#include "player/message/messages/to_game/wager.h"
#include "unit_test/game/decks/double_down_test_deck.h"
#include "unit_test/step/game.h"
#include <memory>
#include <string>

class DoubleDownTest : public GameStepTest<DoubleDownTestDeck> {
public:
  DoubleDownTest() {
    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<DoubleDownMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|100")
        .expect("Player", gp_msg::RoundCompleted);

    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nDouble Down\n");

    send(std::make_shared<DoubleDownMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Win, "1|1|100")
        .expect("Player", gp_msg::RoundCompleted);

    send(std::make_shared<WagerMessage>("Game", "25"))
        .expect("Player", gp_msg::WagerResponse, "Accepted")
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Choice, "Hit\nStand\nSplit\nDouble Down\n");

    send(std::make_shared<DoubleDownMessage>("Game", ""))
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::TableData, anyBody())
        .expect("Player", gp_msg::Bust, "1|1|0")
        .expect("Player", gp_msg::RoundCompleted);
  }

  std::string getName() const override {
    return "DoubleDownTest";
  }
};
