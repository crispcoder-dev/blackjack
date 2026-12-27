#pragma once

#include "card.h"
#include "deck.h"
#include <memory>
#include <vector>

class BustTestDeck : public Deck {
public:
  BustTestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 22, D: 13
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Two));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Queen));

    // P: 25, D: 7
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::King));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Six));

    // P: 23, D: 18
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Two));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Six));

    // P: 23, D: 18. The player's last card, the King, is the first card after STOP
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Two));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Queen));

    // STOP
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::King));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));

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
    cards_.push_back(std::make_shared<Card>(Suit::Diamonds, Rank::Two));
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
