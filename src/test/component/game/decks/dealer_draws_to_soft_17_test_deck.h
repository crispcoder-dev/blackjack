#pragma once

#include "card.h"
#include "deck.h"
#include "test/component/game/decks/deck_filler.h"
#include <memory>
#include <vector>

class DealerDrawsToSoft17TestDeck : public Deck {
public:
  DealerDrawsToSoft17TestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 18 D: Two up, Ace in the hole (soft 13)
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Two));

    // Dealer draws this: Ace+Two+Four = soft 17
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Four));

    // Only drawn if the dealer wrongly hits soft 17: dealer would reach soft 20 and beat 18
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Three));

    appendRemainingCards(cards_);
  }
};
