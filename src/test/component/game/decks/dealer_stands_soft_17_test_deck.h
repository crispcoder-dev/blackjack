#pragma once

#include "card.h"
#include "deck.h"
#include "test/component/game/decks/deck_filler.h"
#include <memory>
#include <vector>

class DealerStandsOnSoft17TestDeck : public Deck {
public:
  DealerStandsOnSoft17TestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 18 D: Six up, Ace in the hole (soft 17)
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Six));

    // Only drawn if the dealer wrongly hits soft 17: dealer would reach soft 19 and beat 18
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Two));

    appendRemainingCards(cards_);
  }
};
