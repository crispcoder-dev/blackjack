#pragma once

#include "card.h"
#include "deck.h"
#include <memory>
#include <vector>

class PushTestDeck : public Deck {
public:
  PushTestDeck() {
    max_size_ = 52;
    reset();
  }

  void reset() override {
    cards_.clear();

    // P: 17 with ace, D: 17
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Three));

    // P: 20, D: 20
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Three));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Seven));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Queen));

    // P:21, D:21
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Four));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Eight));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Five));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Six));

    // P: BJ, D: BJ
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::King));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::King));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ace));
    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Ace));

    // STOP
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Two));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Six));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Nine));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Ten));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Jack));
    cards_.push_back(std::make_shared<Card>(Suit::Spades, Rank::Queen));
    cards_.push_back(std::make_shared<Card>(Suit::Hearts, Rank::Eight));

    cards_.push_back(std::make_shared<Card>(Suit::Clubs, Rank::Two));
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
