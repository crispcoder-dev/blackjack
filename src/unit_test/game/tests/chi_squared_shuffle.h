#pragma once

#include "game/single_deck.h"
#include "unit_test/game/test.h"
#include <map>
#include <utility>
#include <vector>

class ChiSquaredPosition0Test : public GameTest {
public:
  std::string getName() const override {
    return "ChiSquaredPosition0Test";
  }

  bool run() override {
    const int kTrials = 52000;
    const int nCategories = 52;      // cards in a single deck
    const int dof = nCategories - 1; // fixed total => df = 51

    // Observed counts at position 0 for each card identity
    std::map<std::pair<Suit, Rank>, int> counts;
    for (int i = 0; i < kTrials; i++) {
      auto deck = std::make_shared<SingleDeck>();
      deck->shuffleFisherYatesCSPRNG();
      auto card = deck->getCards()[0];
      counts[{ card->getSuit(), card->getRank() }]++;
    }

    const double expected = static_cast<double>(kTrials) / nCategories; // kTrials/52

    // Chi-squared statistic
    double chi2 = 0.0;
    for (const auto &entry : counts) {
      const double o = static_cast<double>(entry.second);
      const double diff = o - expected;
      chi2 += (diff * diff) / expected;
    }

    // Critical values for chi-square with df = 51:
    //   alpha=0.05     => 68.67
    //   alpha=0.01     => 77.39
    //   alpha=0.000001 => 114.08
    //
    // We use alpha = 0.000001, so a correct shuffle fails about once in a
    // million runs. A test that runs on every build cannot use alpha = 0.01,
    // which fails one run in a hundred by construction.
    const double chi2Critical = 114.08;

    return chi2 <= chi2Critical;
  }
};
