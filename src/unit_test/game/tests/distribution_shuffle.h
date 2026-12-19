#pragma once

#include "game/card.h"
#include "game/single_deck.h"
#include "unit_test/game/test.h"
#include <map>
#include <memory>
#include <utility>

class DistributionShuffleTest : public GameTest {
public:
  std::string getName() const override {
    return "DistributionShuffleTest";
  }

  bool run() override {
    const int kTrials = 52000; // 1000 expected occurrences per card
    std::map<std::pair<Suit, Rank>, int> position_zero_counts;

    for (int i = 0; i < kTrials; i++) {
      auto deck = std::make_shared<SingleDeck>();
      deck->shuffleFisherYatesCSPRNG();
      auto card = deck->getCards()[0];
      position_zero_counts[{ card->getSuit(), card->getRank() }]++;
    }

    double expected = static_cast<double>(kTrials) / 52.0; // 1000
    // Each count has a standard deviation of about 31.3 around 1000, so 190 is
    // about 6 standard deviations. A correct shuffle fails about once in 15
    // million runs. At 12% (120) it failed about once in 150 runs.
    double tolerance = expected * 0.19;

    for (const auto &entry : position_zero_counts) {
      if (std::abs(entry.second - expected) > tolerance) {
        return false; // some card is landing here way more/less than expected
      }
    }

    return true;
  }
};
