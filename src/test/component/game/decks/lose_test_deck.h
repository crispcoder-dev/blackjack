#pragma once

#include "card.h"
#include "deck.h"
#include <memory>
#include <vector>

class LoseTestDeck : public Deck {
public:
  LoseTestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // Player stands on 18, dealer has 19
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Nine));

    // Player hits once and stands on 15, dealer has 18
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Four));

    // Player stands on 19, dealer draws from 10 and finishes on 21
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Six));

    // STOP
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::King));

    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Queen));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::King));

    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Queen));
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::King));
  }
};
