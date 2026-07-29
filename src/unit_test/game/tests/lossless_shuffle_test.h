#pragma once

#include "card.h"
#include "game_test.h"
#include "single_deck.h"
#include <memory>
#include <set>
#include <utility>

class LosslessShuffleTest : public GameTest {
public:
  std::string getName() const override {
    return "LosslessShuffleTest";
  }

  bool run() override {
    auto deck = std::make_shared<SingleDeck>();

    std::multiset<std::pair<Suit, Rank>> before;
    for (const auto &c : deck->getCards()) {
      before.insert({ c->getSuit(), c->getRank() });
    }

    deck->shuffleFisherYatesCSPRNG();

    std::multiset<std::pair<Suit, Rank>> after;
    for (const auto &c : deck->getCards()) {
      after.insert({ c->getSuit(), c->getRank() });
    }

    return before == after;
  }
};
