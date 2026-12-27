#pragma once

#include "card.h"
#include "deck.h"
#include "test/component/game/decks/deck_filler.h"
#include <memory>
#include <vector>

class SurrenderDealerAceTestDeck : public Deck {
public:
  SurrenderDealerAceTestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 16 D: Ace up, Five in the hole (soft 16)
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ace));

    // P: soft 18 D: Ace up, Nine in the hole (soft 20)
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Ace));

    // P: pair of Eights D: Ace up, Two in the hole (soft 13)
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Two));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ace));

    appendRemainingCards(cards_);
  }
};
