#pragma once

#include "card.h"
#include "single_deck.h"
#include <cmath>
#include <map>
#include <memory>
#include <set>
#include <utility>

class ShuffleTest {
public:
  ShuffleTest() {}
  bool testShuffleIsLossless() {
    auto deck = std::make_shared<SingleDeck>();

    std::multiset<std::pair<Suit, Rank>> before;
    for (const auto &c : deck->getCards()) {
      before.insert({ c->getSuit(), c->getRank() });
    }

    deck->shuffle();

    std::multiset<std::pair<Suit, Rank>> after;
    for (const auto &c : deck->getCards()) {
      after.insert({ c->getSuit(), c->getRank() });
    }

    return before != after;
  }

  bool testShuffleDistribution() {
    const int kTrials = 52000; // 1000 expected occurrences per card
    std::map<std::pair<Suit, Rank>, int> position_zero_counts;

    for (int i = 0; i < kTrials; i++) {
      auto deck = std::make_shared<SingleDeck>();
      deck->shuffle();
      auto card = deck->getCards()[0];
      position_zero_counts[{ card->getSuit(), card->getRank() }]++;
    }

    double expected = static_cast<double>(kTrials) / 52.0; // 1000
    double tolerance = expected * 0.25;                    // allow 25% deviation

    for (const auto &entry : position_zero_counts) {
      if (std::abs(entry.second - expected) > tolerance) {
        return true; // some card is landing here way more/less than expected
      }
    }
    return false;
  }
};
