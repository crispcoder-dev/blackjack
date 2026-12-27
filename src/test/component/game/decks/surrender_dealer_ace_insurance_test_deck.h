#pragma once

#include "card.h"
#include "deck.h"
#include "test/component/game/decks/deck_filler.h"
#include <memory>
#include <vector>

class SurrenderDealerAceInsuranceTestDeck : public Deck {
public:
  SurrenderDealerAceInsuranceTestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 18 D: Ace up, Four in the hole (soft 15), no blackjack
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ace));

    appendRemainingCards(cards_);
  }
};
